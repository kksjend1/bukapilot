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
void live_H(double *in_vec, double *out_7280294099609960781);
void live_err_fun(double *nom_x, double *delta_x, double *out_4663241245342710825);
void live_inv_err_fun(double *nom_x, double *true_x, double *out_3475818642337437794);
void live_H_mod_fun(double *state, double *out_2324691808919565810);
void live_f_fun(double *state, double dt, double *out_5090507600688152337);
void live_F_fun(double *state, double dt, double *out_399146628291091122);
void live_h_4(double *state, double *unused, double *out_6306231144196555245);
void live_H_4(double *state, double *unused, double *out_2305305925007387983);
void live_h_9(double *state, double *unused, double *out_7546105636158053569);
void live_H_9(double *state, double *unused, double *out_2546495571636978628);
void live_h_10(double *state, double *unused, double *out_294240718243660327);
void live_H_10(double *state, double *unused, double *out_2168563125040202375);
void live_h_12(double *state, double *unused, double *out_5207469940266435395);
void live_H_12(double *state, double *unused, double *out_7324762333039349778);
void live_h_35(double *state, double *unused, double *out_3805607404664284719);
void live_H_35(double *state, double *unused, double *out_5671967982379995359);
void live_h_32(double *state, double *unused, double *out_1287583720179497412);
void live_H_32(double *state, double *unused, double *out_2785486559531540863);
void live_h_13(double *state, double *unused, double *out_513389233053716913);
void live_H_13(double *state, double *unused, double *out_3075659488274469486);
void live_h_14(double *state, double *unused, double *out_7546105636158053569);
void live_H_14(double *state, double *unused, double *out_2546495571636978628);
void live_h_33(double *state, double *unused, double *out_8363821057395757916);
void live_H_33(double *state, double *unused, double *out_8822524987018852963);
void live_predict(double *in_x, double *in_P, double *in_Q, double dt);
}