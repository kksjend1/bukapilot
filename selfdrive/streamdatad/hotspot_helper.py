import dbus
import subprocess
import uuid
import os
from pathlib import Path

HOTSPOT_PREFIX = "KommuAssist_"
NM_BUS_NAME = 'org.freedesktop.NetworkManager'
NM_OBJECT_PATH = '/org/freedesktop/NetworkManager'
NM_IFACE = 'org.freedesktop.NetworkManager'
NM_SETTINGS_PATH = '/org/freedesktop/NetworkManager/Settings'
NM_SETTINGS_IFACE = 'org.freedesktop.NetworkManager.Settings'
NM_CONNECTION_IFACE = 'org.freedesktop.NetworkManager.Settings.Connection'
NM_DEVICE_IFACE = 'org.freedesktop.NetworkManager.Device'
NM_ACTIVE_CONN_IFACE = 'org.freedesktop.NetworkManager.Connection.Active'

def get_serial():
  serial_path = Path("/proc/cpuinfo")
  if serial_path.exists():
    with open(serial_path) as f:
      for line in f:
        if line.startswith("Serial"):
          return line.split(":")[1].strip()
  return "00000000"

class HotspotHelper:
  def __init__(self, phys_iface="wlan0", virt_iface="wlan1"):
    self.phys_iface = phys_iface
    self.virt_iface = virt_iface
    self.bus = dbus.SystemBus()
    self.nm = self.bus.get_object(NM_BUS_NAME, NM_OBJECT_PATH)
    self.settings = self.bus.get_object(NM_BUS_NAME, NM_SETTINGS_PATH)
    serial = get_serial()
    self.ssid = f"{HOTSPOT_PREFIX}{serial}"
    self.password = serial
    self.conn_path = self._get_hotspot_connection_path()

  def _prepare_interface(self):
    if not os.path.exists(f"/sys/class/net/{self.virt_iface}"):
      subprocess.run(["sudo", "iw", "dev", self.phys_iface, "interface", "add", self.virt_iface, "type", "__ap"], check=True)
      with open(f"/sys/class/net/{self.phys_iface}/address", "r") as f:
        phys_mac = f.read().strip()
      virt_mac = phys_mac[:-1] + 'b'
      subprocess.run(["sudo", "ip", "link", "set", "dev", self.virt_iface, "address", virt_mac], check=True)
    subprocess.run(["sudo", "ip", "link", "set", self.virt_iface, "up"], check=True)

  def _get_hotspot_connection_path(self):
    s_iface = dbus.Interface(self.settings, NM_SETTINGS_IFACE)
    for path in s_iface.ListConnections():
      conn = self.bus.get_object(NM_BUS_NAME, path)
      settings = dbus.Interface(conn, NM_CONNECTION_IFACE).GetSettings()
      if (val := settings.get('802-11-wireless', {}).get('ssid')) and ''.join([chr(b) for b in val]) == self.ssid:
        return path
    return None

  def _create_hotspot_connection(self):
    c_settings = {
      'connection': {
        'type': '802-11-wireless',
        'uuid': str(uuid.uuid4()),
        'id': self.ssid,
        'interface-name': self.virt_iface,
        'autoconnect': False,
      },
      '802-11-wireless': {
        'ssid': dbus.ByteArray(self.ssid.encode("utf-8")),
        'mode': 'ap',
      },
      '802-11-wireless-security': {
        'key-mgmt': 'wpa-psk',
        'psk': self.password,
      },
      'ipv4': {'method': 'shared'},
      'ipv6': {'method': 'ignore'},
    }
    self.conn_path = dbus.Interface(self.settings, NM_SETTINGS_IFACE).AddConnection(c_settings)

  def enable_hotspot(self):
    self._prepare_interface()
    if not self.conn_path:
      self._create_hotspot_connection()
    nm_iface = dbus.Interface(self.nm, NM_IFACE)
    dev_path = None
    for p in nm_iface.GetDevices():
      dev_obj = self.bus.get_object(NM_BUS_NAME, p)
      if dbus.Interface(dev_obj, dbus.PROPERTIES_IFACE).Get(NM_DEVICE_IFACE, "Interface") == self.virt_iface:
        dev_path = p
        break
    if dev_path:
      nm_iface.ActivateConnection(self.conn_path, dev_path, "/")

  def disable_hotspot(self):
    nm_iface = dbus.Interface(self.nm, NM_IFACE)
    active = dbus.Interface(self.nm, dbus.PROPERTIES_IFACE).Get(NM_IFACE, "ActiveConnections")
    for a_path in active:
      ac_obj = self.bus.get_object(NM_BUS_NAME, a_path)
      ac_props = dbus.Interface(ac_obj, dbus.PROPERTIES_IFACE)
      if str(ac_props.Get(NM_ACTIVE_CONN_IFACE, "Connection")) == str(self.conn_path):
        nm_iface.DeactivateConnection(a_path)
        break
    subprocess.run(["sudo", "ip", "link", "set", self.virt_iface, "down"], check=False)
    subprocess.run(["sudo", "ip", "addr", "flush", "dev", self.virt_iface], check=False)
