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
void live_H(double *in_vec, double *out_6920874732457584988);
void live_err_fun(double *nom_x, double *delta_x, double *out_2263830620274495975);
void live_inv_err_fun(double *nom_x, double *true_x, double *out_7585308367914608673);
void live_H_mod_fun(double *state, double *out_6531806716772107627);
void live_f_fun(double *state, double dt, double *out_3339116919856424494);
void live_F_fun(double *state, double dt, double *out_4824147510715133114);
void live_h_4(double *state, double *unused, double *out_8168580597718413685);
void live_H_4(double *state, double *unused, double *out_6062939863838680287);
void live_h_9(double *state, double *unused, double *out_5838158772041720169);
void live_H_9(double *state, double *unused, double *out_5096585274606423859);
void live_h_10(double *state, double *unused, double *out_4528079151690691188);
void live_H_10(double *state, double *unused, double *out_6264488982560900118);
void live_h_12(double *state, double *unused, double *out_8575526050694438511);
void live_H_12(double *state, double *unused, double *out_318318513204052709);
void live_h_35(double *state, double *unused, double *out_3979721216494247110);
void live_H_35(double *state, double *unused, double *out_2427244519120961000);
void live_h_32(double *state, double *unused, double *out_2359445076716510408);
void live_H_32(double *state, double *unused, double *out_8885977367557523484);
void live_h_13(double *state, double *unused, double *out_8627264675412231548);
void live_H_13(double *state, double *unused, double *out_3997248522482082076);
void live_h_14(double *state, double *unused, double *out_5838158772041720169);
void live_H_14(double *state, double *unused, double *out_5096585274606423859);
void live_h_33(double *state, double *unused, double *out_2624011363208024776);
void live_H_33(double *state, double *unused, double *out_5577801523759818604);
void live_predict(double *in_x, double *in_P, double *in_Q, double dt);
}