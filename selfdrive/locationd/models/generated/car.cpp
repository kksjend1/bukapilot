#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double mass;

void set_mass(double x){ mass = x;}

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_6282686759212871918) {
   out_6282686759212871918[0] = delta_x[0] + nom_x[0];
   out_6282686759212871918[1] = delta_x[1] + nom_x[1];
   out_6282686759212871918[2] = delta_x[2] + nom_x[2];
   out_6282686759212871918[3] = delta_x[3] + nom_x[3];
   out_6282686759212871918[4] = delta_x[4] + nom_x[4];
   out_6282686759212871918[5] = delta_x[5] + nom_x[5];
   out_6282686759212871918[6] = delta_x[6] + nom_x[6];
   out_6282686759212871918[7] = delta_x[7] + nom_x[7];
   out_6282686759212871918[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2234316790435590366) {
   out_2234316790435590366[0] = -nom_x[0] + true_x[0];
   out_2234316790435590366[1] = -nom_x[1] + true_x[1];
   out_2234316790435590366[2] = -nom_x[2] + true_x[2];
   out_2234316790435590366[3] = -nom_x[3] + true_x[3];
   out_2234316790435590366[4] = -nom_x[4] + true_x[4];
   out_2234316790435590366[5] = -nom_x[5] + true_x[5];
   out_2234316790435590366[6] = -nom_x[6] + true_x[6];
   out_2234316790435590366[7] = -nom_x[7] + true_x[7];
   out_2234316790435590366[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_5420498176398938958) {
   out_5420498176398938958[0] = 1.0;
   out_5420498176398938958[1] = 0.0;
   out_5420498176398938958[2] = 0.0;
   out_5420498176398938958[3] = 0.0;
   out_5420498176398938958[4] = 0.0;
   out_5420498176398938958[5] = 0.0;
   out_5420498176398938958[6] = 0.0;
   out_5420498176398938958[7] = 0.0;
   out_5420498176398938958[8] = 0.0;
   out_5420498176398938958[9] = 0.0;
   out_5420498176398938958[10] = 1.0;
   out_5420498176398938958[11] = 0.0;
   out_5420498176398938958[12] = 0.0;
   out_5420498176398938958[13] = 0.0;
   out_5420498176398938958[14] = 0.0;
   out_5420498176398938958[15] = 0.0;
   out_5420498176398938958[16] = 0.0;
   out_5420498176398938958[17] = 0.0;
   out_5420498176398938958[18] = 0.0;
   out_5420498176398938958[19] = 0.0;
   out_5420498176398938958[20] = 1.0;
   out_5420498176398938958[21] = 0.0;
   out_5420498176398938958[22] = 0.0;
   out_5420498176398938958[23] = 0.0;
   out_5420498176398938958[24] = 0.0;
   out_5420498176398938958[25] = 0.0;
   out_5420498176398938958[26] = 0.0;
   out_5420498176398938958[27] = 0.0;
   out_5420498176398938958[28] = 0.0;
   out_5420498176398938958[29] = 0.0;
   out_5420498176398938958[30] = 1.0;
   out_5420498176398938958[31] = 0.0;
   out_5420498176398938958[32] = 0.0;
   out_5420498176398938958[33] = 0.0;
   out_5420498176398938958[34] = 0.0;
   out_5420498176398938958[35] = 0.0;
   out_5420498176398938958[36] = 0.0;
   out_5420498176398938958[37] = 0.0;
   out_5420498176398938958[38] = 0.0;
   out_5420498176398938958[39] = 0.0;
   out_5420498176398938958[40] = 1.0;
   out_5420498176398938958[41] = 0.0;
   out_5420498176398938958[42] = 0.0;
   out_5420498176398938958[43] = 0.0;
   out_5420498176398938958[44] = 0.0;
   out_5420498176398938958[45] = 0.0;
   out_5420498176398938958[46] = 0.0;
   out_5420498176398938958[47] = 0.0;
   out_5420498176398938958[48] = 0.0;
   out_5420498176398938958[49] = 0.0;
   out_5420498176398938958[50] = 1.0;
   out_5420498176398938958[51] = 0.0;
   out_5420498176398938958[52] = 0.0;
   out_5420498176398938958[53] = 0.0;
   out_5420498176398938958[54] = 0.0;
   out_5420498176398938958[55] = 0.0;
   out_5420498176398938958[56] = 0.0;
   out_5420498176398938958[57] = 0.0;
   out_5420498176398938958[58] = 0.0;
   out_5420498176398938958[59] = 0.0;
   out_5420498176398938958[60] = 1.0;
   out_5420498176398938958[61] = 0.0;
   out_5420498176398938958[62] = 0.0;
   out_5420498176398938958[63] = 0.0;
   out_5420498176398938958[64] = 0.0;
   out_5420498176398938958[65] = 0.0;
   out_5420498176398938958[66] = 0.0;
   out_5420498176398938958[67] = 0.0;
   out_5420498176398938958[68] = 0.0;
   out_5420498176398938958[69] = 0.0;
   out_5420498176398938958[70] = 1.0;
   out_5420498176398938958[71] = 0.0;
   out_5420498176398938958[72] = 0.0;
   out_5420498176398938958[73] = 0.0;
   out_5420498176398938958[74] = 0.0;
   out_5420498176398938958[75] = 0.0;
   out_5420498176398938958[76] = 0.0;
   out_5420498176398938958[77] = 0.0;
   out_5420498176398938958[78] = 0.0;
   out_5420498176398938958[79] = 0.0;
   out_5420498176398938958[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6943107818404083068) {
   out_6943107818404083068[0] = state[0];
   out_6943107818404083068[1] = state[1];
   out_6943107818404083068[2] = state[2];
   out_6943107818404083068[3] = state[3];
   out_6943107818404083068[4] = state[4];
   out_6943107818404083068[5] = dt*((-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]))*state[6] - 9.8000000000000007*state[8] + stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*state[1]) + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*state[4])) + state[5];
   out_6943107818404083068[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6943107818404083068[7] = state[7];
   out_6943107818404083068[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7931168547485550689) {
   out_7931168547485550689[0] = 1;
   out_7931168547485550689[1] = 0;
   out_7931168547485550689[2] = 0;
   out_7931168547485550689[3] = 0;
   out_7931168547485550689[4] = 0;
   out_7931168547485550689[5] = 0;
   out_7931168547485550689[6] = 0;
   out_7931168547485550689[7] = 0;
   out_7931168547485550689[8] = 0;
   out_7931168547485550689[9] = 0;
   out_7931168547485550689[10] = 1;
   out_7931168547485550689[11] = 0;
   out_7931168547485550689[12] = 0;
   out_7931168547485550689[13] = 0;
   out_7931168547485550689[14] = 0;
   out_7931168547485550689[15] = 0;
   out_7931168547485550689[16] = 0;
   out_7931168547485550689[17] = 0;
   out_7931168547485550689[18] = 0;
   out_7931168547485550689[19] = 0;
   out_7931168547485550689[20] = 1;
   out_7931168547485550689[21] = 0;
   out_7931168547485550689[22] = 0;
   out_7931168547485550689[23] = 0;
   out_7931168547485550689[24] = 0;
   out_7931168547485550689[25] = 0;
   out_7931168547485550689[26] = 0;
   out_7931168547485550689[27] = 0;
   out_7931168547485550689[28] = 0;
   out_7931168547485550689[29] = 0;
   out_7931168547485550689[30] = 1;
   out_7931168547485550689[31] = 0;
   out_7931168547485550689[32] = 0;
   out_7931168547485550689[33] = 0;
   out_7931168547485550689[34] = 0;
   out_7931168547485550689[35] = 0;
   out_7931168547485550689[36] = 0;
   out_7931168547485550689[37] = 0;
   out_7931168547485550689[38] = 0;
   out_7931168547485550689[39] = 0;
   out_7931168547485550689[40] = 1;
   out_7931168547485550689[41] = 0;
   out_7931168547485550689[42] = 0;
   out_7931168547485550689[43] = 0;
   out_7931168547485550689[44] = 0;
   out_7931168547485550689[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/(mass*state[1]) + (-stiffness_front - stiffness_rear)*state[5]/(mass*state[4]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/(mass*state[4]));
   out_7931168547485550689[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*pow(state[1], 2));
   out_7931168547485550689[47] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_7931168547485550689[48] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_7931168547485550689[49] = dt*((-1 - (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*pow(state[4], 2)))*state[6] - (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*pow(state[4], 2)));
   out_7931168547485550689[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/(mass*state[4]) + 1;
   out_7931168547485550689[51] = dt*(-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]));
   out_7931168547485550689[52] = dt*stiffness_front*state[0]/(mass*state[1]);
   out_7931168547485550689[53] = -9.8000000000000007*dt;
   out_7931168547485550689[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7931168547485550689[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7931168547485550689[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7931168547485550689[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7931168547485550689[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7931168547485550689[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7931168547485550689[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7931168547485550689[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7931168547485550689[62] = 0;
   out_7931168547485550689[63] = 0;
   out_7931168547485550689[64] = 0;
   out_7931168547485550689[65] = 0;
   out_7931168547485550689[66] = 0;
   out_7931168547485550689[67] = 0;
   out_7931168547485550689[68] = 0;
   out_7931168547485550689[69] = 0;
   out_7931168547485550689[70] = 1;
   out_7931168547485550689[71] = 0;
   out_7931168547485550689[72] = 0;
   out_7931168547485550689[73] = 0;
   out_7931168547485550689[74] = 0;
   out_7931168547485550689[75] = 0;
   out_7931168547485550689[76] = 0;
   out_7931168547485550689[77] = 0;
   out_7931168547485550689[78] = 0;
   out_7931168547485550689[79] = 0;
   out_7931168547485550689[80] = 1;
}
void h_25(double *state, double *unused, double *out_7444763118542791186) {
   out_7444763118542791186[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2500839856574920847) {
   out_2500839856574920847[0] = 0;
   out_2500839856574920847[1] = 0;
   out_2500839856574920847[2] = 0;
   out_2500839856574920847[3] = 0;
   out_2500839856574920847[4] = 0;
   out_2500839856574920847[5] = 0;
   out_2500839856574920847[6] = 1;
   out_2500839856574920847[7] = 0;
   out_2500839856574920847[8] = 0;
}
void h_24(double *state, double *unused, double *out_4791169047159851976) {
   out_4791169047159851976[0] = state[4];
   out_4791169047159851976[1] = state[5];
}
void H_24(double *state, double *unused, double *out_328190257569421281) {
   out_328190257569421281[0] = 0;
   out_328190257569421281[1] = 0;
   out_328190257569421281[2] = 0;
   out_328190257569421281[3] = 0;
   out_328190257569421281[4] = 1;
   out_328190257569421281[5] = 0;
   out_328190257569421281[6] = 0;
   out_328190257569421281[7] = 0;
   out_328190257569421281[8] = 0;
   out_328190257569421281[9] = 0;
   out_328190257569421281[10] = 0;
   out_328190257569421281[11] = 0;
   out_328190257569421281[12] = 0;
   out_328190257569421281[13] = 0;
   out_328190257569421281[14] = 1;
   out_328190257569421281[15] = 0;
   out_328190257569421281[16] = 0;
   out_328190257569421281[17] = 0;
}
void h_30(double *state, double *unused, double *out_7719957180827297075) {
   out_7719957180827297075[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5019172815082169474) {
   out_5019172815082169474[0] = 0;
   out_5019172815082169474[1] = 0;
   out_5019172815082169474[2] = 0;
   out_5019172815082169474[3] = 0;
   out_5019172815082169474[4] = 1;
   out_5019172815082169474[5] = 0;
   out_5019172815082169474[6] = 0;
   out_5019172815082169474[7] = 0;
   out_5019172815082169474[8] = 0;
}
void h_26(double *state, double *unused, double *out_4327745375468405395) {
   out_4327745375468405395[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1240663462299135377) {
   out_1240663462299135377[0] = 0;
   out_1240663462299135377[1] = 0;
   out_1240663462299135377[2] = 0;
   out_1240663462299135377[3] = 0;
   out_1240663462299135377[4] = 0;
   out_1240663462299135377[5] = 0;
   out_1240663462299135377[6] = 0;
   out_1240663462299135377[7] = 1;
   out_1240663462299135377[8] = 0;
}
void h_27(double *state, double *unused, double *out_6501253265641128751) {
   out_6501253265641128751[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4201619785353112262) {
   out_4201619785353112262[0] = 0;
   out_4201619785353112262[1] = 0;
   out_4201619785353112262[2] = 0;
   out_4201619785353112262[3] = 1;
   out_4201619785353112262[4] = 0;
   out_4201619785353112262[5] = 0;
   out_4201619785353112262[6] = 0;
   out_4201619785353112262[7] = 0;
   out_4201619785353112262[8] = 0;
}
void h_29(double *state, double *unused, double *out_6776447327925634640) {
   out_6776447327925634640[0] = state[1];
}
void H_29(double *state, double *unused, double *out_1516625129238295167) {
   out_1516625129238295167[0] = 0;
   out_1516625129238295167[1] = 1;
   out_1516625129238295167[2] = 0;
   out_1516625129238295167[3] = 0;
   out_1516625129238295167[4] = 0;
   out_1516625129238295167[5] = 0;
   out_1516625129238295167[6] = 0;
   out_1516625129238295167[7] = 0;
   out_1516625129238295167[8] = 0;
}
void h_28(double *state, double *unused, double *out_7104569150317606268) {
   out_7104569150317606268[0] = state[0];
}
void H_28(double *state, double *unused, double *out_447005142327031084) {
   out_447005142327031084[0] = 1;
   out_447005142327031084[1] = 0;
   out_447005142327031084[2] = 0;
   out_447005142327031084[3] = 0;
   out_447005142327031084[4] = 0;
   out_447005142327031084[5] = 0;
   out_447005142327031084[6] = 0;
   out_447005142327031084[7] = 0;
   out_447005142327031084[8] = 0;
}
void h_31(double *state, double *unused, double *out_2362103478448218546) {
   out_2362103478448218546[0] = state[8];
}
void H_31(double *state, double *unused, double *out_1866871564532486853) {
   out_1866871564532486853[0] = 0;
   out_1866871564532486853[1] = 0;
   out_1866871564532486853[2] = 0;
   out_1866871564532486853[3] = 0;
   out_1866871564532486853[4] = 0;
   out_1866871564532486853[5] = 0;
   out_1866871564532486853[6] = 0;
   out_1866871564532486853[7] = 0;
   out_1866871564532486853[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_6282686759212871918) {
  err_fun(nom_x, delta_x, out_6282686759212871918);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2234316790435590366) {
  inv_err_fun(nom_x, true_x, out_2234316790435590366);
}
void car_H_mod_fun(double *state, double *out_5420498176398938958) {
  H_mod_fun(state, out_5420498176398938958);
}
void car_f_fun(double *state, double dt, double *out_6943107818404083068) {
  f_fun(state,  dt, out_6943107818404083068);
}
void car_F_fun(double *state, double dt, double *out_7931168547485550689) {
  F_fun(state,  dt, out_7931168547485550689);
}
void car_h_25(double *state, double *unused, double *out_7444763118542791186) {
  h_25(state, unused, out_7444763118542791186);
}
void car_H_25(double *state, double *unused, double *out_2500839856574920847) {
  H_25(state, unused, out_2500839856574920847);
}
void car_h_24(double *state, double *unused, double *out_4791169047159851976) {
  h_24(state, unused, out_4791169047159851976);
}
void car_H_24(double *state, double *unused, double *out_328190257569421281) {
  H_24(state, unused, out_328190257569421281);
}
void car_h_30(double *state, double *unused, double *out_7719957180827297075) {
  h_30(state, unused, out_7719957180827297075);
}
void car_H_30(double *state, double *unused, double *out_5019172815082169474) {
  H_30(state, unused, out_5019172815082169474);
}
void car_h_26(double *state, double *unused, double *out_4327745375468405395) {
  h_26(state, unused, out_4327745375468405395);
}
void car_H_26(double *state, double *unused, double *out_1240663462299135377) {
  H_26(state, unused, out_1240663462299135377);
}
void car_h_27(double *state, double *unused, double *out_6501253265641128751) {
  h_27(state, unused, out_6501253265641128751);
}
void car_H_27(double *state, double *unused, double *out_4201619785353112262) {
  H_27(state, unused, out_4201619785353112262);
}
void car_h_29(double *state, double *unused, double *out_6776447327925634640) {
  h_29(state, unused, out_6776447327925634640);
}
void car_H_29(double *state, double *unused, double *out_1516625129238295167) {
  H_29(state, unused, out_1516625129238295167);
}
void car_h_28(double *state, double *unused, double *out_7104569150317606268) {
  h_28(state, unused, out_7104569150317606268);
}
void car_H_28(double *state, double *unused, double *out_447005142327031084) {
  H_28(state, unused, out_447005142327031084);
}
void car_h_31(double *state, double *unused, double *out_2362103478448218546) {
  h_31(state, unused, out_2362103478448218546);
}
void car_H_31(double *state, double *unused, double *out_1866871564532486853) {
  H_31(state, unused, out_1866871564532486853);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_mass(double x) {
  set_mass(x);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "mass", car_set_mass },
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
