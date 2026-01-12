#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_6487016804233017511);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6994791225061329940);
void car_H_mod_fun(double *state, double *out_4270953035465103197);
void car_f_fun(double *state, double dt, double *out_1365327773665125288);
void car_F_fun(double *state, double dt, double *out_6904032687074794535);
void car_h_25(double *state, double *unused, double *out_4734269361041131747);
void car_H_25(double *state, double *unused, double *out_4922235190447134040);
void car_h_24(double *state, double *unused, double *out_8325179553944806344);
void car_H_24(double *state, double *unused, double *out_7094884789452633606);
void car_h_30(double *state, double *unused, double *out_7267863581646926598);
void car_H_30(double *state, double *unused, double *out_2403902231939885413);
void car_h_26(double *state, double *unused, double *out_6181136933290462271);
void car_H_26(double *state, double *unused, double *out_8663738509321190264);
void car_h_27(double *state, double *unused, double *out_5337585245717609264);
void car_H_27(double *state, double *unused, double *out_180308160755942196);
void car_h_29(double *state, double *unused, double *out_8285311236073094225);
void car_H_29(double *state, double *unused, double *out_1893670887625493229);
void car_h_28(double *state, double *unused, double *out_2957413873083390915);
void car_H_28(double *state, double *unused, double *out_6976069904695023803);
void car_h_31(double *state, double *unused, double *out_1096819832787109397);
void car_H_31(double *state, double *unused, double *out_4891589228570173612);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}