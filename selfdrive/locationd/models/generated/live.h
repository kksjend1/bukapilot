#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void live_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_9(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_12(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_35(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_32(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_33(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_H(double *in_vec, double *out_2720985844501044868);
void live_err_fun(double *nom_x, double *delta_x, double *out_2762847711262914418);
void live_inv_err_fun(double *nom_x, double *true_x, double *out_1634682196728018218);
void live_H_mod_fun(double *state, double *out_8377694838251790220);
void live_f_fun(double *state, double dt, double *out_5336885148168142216);
void live_F_fun(double *state, double dt, double *out_5469490586767151973);
void live_h_4(double *state, double *unused, double *out_8523110155308420050);
void live_H_4(double *state, double *unused, double *out_7059326376219750880);
void live_h_9(double *state, double *unused, double *out_7716354673153797649);
void live_H_9(double *state, double *unused, double *out_227892559044696590);
void live_h_10(double *state, double *unused, double *out_3358946700191848874);
void live_H_10(double *state, double *unused, double *out_2521485502735601116);
void live_h_12(double *state, double *unused, double *out_5702092142269913254);
void live_H_12(double *state, double *unused, double *out_2039869968187789085);
void live_h_35(double *state, double *unused, double *out_118442830321830668);
void live_H_35(double *state, double *unused, double *out_3692664318847143504);
void live_h_32(double *state, double *unused, double *out_993602612141761610);
void live_H_32(double *state, double *unused, double *out_5337503828558043106);
void live_h_13(double *state, double *unused, double *out_4808397372175077881);
void live_H_13(double *state, double *unused, double *out_2381432564647164519);
void live_h_14(double *state, double *unused, double *out_7716354673153797649);
void live_H_14(double *state, double *unused, double *out_227892559044696590);
void live_h_33(double *state, double *unused, double *out_5999926763775163718);
void live_H_33(double *state, double *unused, double *out_542107314208285900);
void live_predict(double *in_x, double *in_P, double *in_Q, double dt);
}