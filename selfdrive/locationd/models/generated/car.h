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
void car_err_fun(double *nom_x, double *delta_x, double *out_2016754466856318538);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_23007466546254175);
void car_H_mod_fun(double *state, double *out_869074123927771226);
void car_f_fun(double *state, double dt, double *out_5628452011900247867);
void car_F_fun(double *state, double dt, double *out_3436205322117192248);
void car_h_25(double *state, double *unused, double *out_2967394112521917607);
void car_H_25(double *state, double *unused, double *out_1374408566128067938);
void car_h_24(double *state, double *unused, double *out_1921634987834026850);
void car_H_24(double *state, double *unused, double *out_903951084084729214);
void car_h_30(double *state, double *unused, double *out_3620433813954377556);
void car_H_30(double *state, double *unused, double *out_1245069618984827868);
void car_h_26(double *state, double *unused, double *out_8570485537796126806);
void car_H_26(double *state, double *unused, double *out_2367094752745988286);
void car_h_27(double *state, double *unused, double *out_2139844279670960788);
void car_H_27(double *state, double *unused, double *out_929693692815597043);
void car_h_29(double *state, double *unused, double *out_8622107081615223201);
void car_H_29(double *state, double *unused, double *out_1755300963299220052);
void car_h_28(double *state, double *unused, double *out_6656465184595036352);
void car_H_28(double *state, double *unused, double *out_3718931234864546303);
void car_h_31(double *state, double *unused, double *out_6604843640775939957);
void car_H_31(double *state, double *unused, double *out_1405054528005028366);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}