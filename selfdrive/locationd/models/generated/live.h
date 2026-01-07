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
void live_H(double *in_vec, double *out_7102812635084157873);
void live_err_fun(double *nom_x, double *delta_x, double *out_8407027716974199326);
void live_inv_err_fun(double *nom_x, double *true_x, double *out_3040773736255225280);
void live_H_mod_fun(double *state, double *out_4637278518957961222);
void live_f_fun(double *state, double dt, double *out_5971826680307941932);
void live_F_fun(double *state, double dt, double *out_6758982511566738644);
void live_h_4(double *state, double *unused, double *out_4038732312765463388);
void live_H_4(double *state, double *unused, double *out_2999829544733597174);
void live_h_9(double *state, double *unused, double *out_1545950745385905990);
void live_H_9(double *state, double *unused, double *out_4287389390530850296);
void live_h_10(double *state, double *unused, double *out_2621265873158348386);
void live_H_10(double *state, double *unused, double *out_5330463519706216170);
void live_h_12(double *state, double *unused, double *out_8622997487149734782);
void live_H_12(double *state, double *unused, double *out_9065656151933221446);
void live_h_35(double *state, double *unused, double *out_3379437633554350204);
void live_H_35(double *state, double *unused, double *out_7412861801273867027);
void live_h_32(double *state, double *unused, double *out_3553118439557412217);
void live_H_32(double *state, double *unused, double *out_3851866725032898868);
void live_h_13(double *state, double *unused, double *out_2627126554667536261);
void live_H_13(double *state, double *unused, double *out_2910602313538979594);
void live_h_14(double *state, double *unused, double *out_1545950745385905990);
void live_H_14(double *state, double *unused, double *out_4287389390530850296);
void live_h_33(double *state, double *unused, double *out_7766838908005785546);
void live_H_33(double *state, double *unused, double *out_7883325267796826985);
void live_predict(double *in_x, double *in_P, double *in_Q, double dt);
}