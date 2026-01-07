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
void car_err_fun(double *nom_x, double *delta_x, double *out_6282686759212871918);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2234316790435590366);
void car_H_mod_fun(double *state, double *out_5420498176398938958);
void car_f_fun(double *state, double dt, double *out_6943107818404083068);
void car_F_fun(double *state, double dt, double *out_7931168547485550689);
void car_h_25(double *state, double *unused, double *out_7444763118542791186);
void car_H_25(double *state, double *unused, double *out_2500839856574920847);
void car_h_24(double *state, double *unused, double *out_4791169047159851976);
void car_H_24(double *state, double *unused, double *out_328190257569421281);
void car_h_30(double *state, double *unused, double *out_7719957180827297075);
void car_H_30(double *state, double *unused, double *out_5019172815082169474);
void car_h_26(double *state, double *unused, double *out_4327745375468405395);
void car_H_26(double *state, double *unused, double *out_1240663462299135377);
void car_h_27(double *state, double *unused, double *out_6501253265641128751);
void car_H_27(double *state, double *unused, double *out_4201619785353112262);
void car_h_29(double *state, double *unused, double *out_6776447327925634640);
void car_H_29(double *state, double *unused, double *out_1516625129238295167);
void car_h_28(double *state, double *unused, double *out_7104569150317606268);
void car_H_28(double *state, double *unused, double *out_447005142327031084);
void car_h_31(double *state, double *unused, double *out_2362103478448218546);
void car_H_31(double *state, double *unused, double *out_1866871564532486853);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}