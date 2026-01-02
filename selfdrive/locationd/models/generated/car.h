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
void car_err_fun(double *nom_x, double *delta_x, double *out_4283895036374415134);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3268940021360494205);
void car_H_mod_fun(double *state, double *out_7136379210999126258);
void car_f_fun(double *state, double dt, double *out_2007407517138803679);
void car_F_fun(double *state, double dt, double *out_7790400859454753513);
void car_h_25(double *state, double *unused, double *out_2290013455850659620);
void car_H_25(double *state, double *unused, double *out_2117176636798188121);
void car_h_24(double *state, double *unused, double *out_6106557841897916165);
void car_H_24(double *state, double *unused, double *out_55472962207311445);
void car_h_30(double *state, double *unused, double *out_2435533280071314591);
void car_H_30(double *state, double *unused, double *out_2410519693329420077);
void car_h_26(double *state, double *unused, double *out_3313077969423549579);
void car_H_26(double *state, double *unused, double *out_1624326682075868103);
void car_h_27(double *state, double *unused, double *out_7515920671685984567);
void car_H_27(double *state, double *unused, double *out_4585283005129844988);
void car_h_29(double *state, double *unused, double *out_7293373873769544699);
void car_H_29(double *state, double *unused, double *out_1900288349015027893);
void car_h_28(double *state, double *unused, double *out_5929150134362721404);
void car_H_28(double *state, double *unused, double *out_63341922550298358);
void car_h_31(double *state, double *unused, double *out_1347436072403362730);
void car_H_31(double *state, double *unused, double *out_2250534784309219579);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}