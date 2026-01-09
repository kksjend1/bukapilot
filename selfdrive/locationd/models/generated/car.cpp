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
void err_fun(double *nom_x, double *delta_x, double *out_2016754466856318538) {
   out_2016754466856318538[0] = delta_x[0] + nom_x[0];
   out_2016754466856318538[1] = delta_x[1] + nom_x[1];
   out_2016754466856318538[2] = delta_x[2] + nom_x[2];
   out_2016754466856318538[3] = delta_x[3] + nom_x[3];
   out_2016754466856318538[4] = delta_x[4] + nom_x[4];
   out_2016754466856318538[5] = delta_x[5] + nom_x[5];
   out_2016754466856318538[6] = delta_x[6] + nom_x[6];
   out_2016754466856318538[7] = delta_x[7] + nom_x[7];
   out_2016754466856318538[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_23007466546254175) {
   out_23007466546254175[0] = -nom_x[0] + true_x[0];
   out_23007466546254175[1] = -nom_x[1] + true_x[1];
   out_23007466546254175[2] = -nom_x[2] + true_x[2];
   out_23007466546254175[3] = -nom_x[3] + true_x[3];
   out_23007466546254175[4] = -nom_x[4] + true_x[4];
   out_23007466546254175[5] = -nom_x[5] + true_x[5];
   out_23007466546254175[6] = -nom_x[6] + true_x[6];
   out_23007466546254175[7] = -nom_x[7] + true_x[7];
   out_23007466546254175[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_869074123927771226) {
   out_869074123927771226[0] = 1.0;
   out_869074123927771226[1] = 0.0;
   out_869074123927771226[2] = 0.0;
   out_869074123927771226[3] = 0.0;
   out_869074123927771226[4] = 0.0;
   out_869074123927771226[5] = 0.0;
   out_869074123927771226[6] = 0.0;
   out_869074123927771226[7] = 0.0;
   out_869074123927771226[8] = 0.0;
   out_869074123927771226[9] = 0.0;
   out_869074123927771226[10] = 1.0;
   out_869074123927771226[11] = 0.0;
   out_869074123927771226[12] = 0.0;
   out_869074123927771226[13] = 0.0;
   out_869074123927771226[14] = 0.0;
   out_869074123927771226[15] = 0.0;
   out_869074123927771226[16] = 0.0;
   out_869074123927771226[17] = 0.0;
   out_869074123927771226[18] = 0.0;
   out_869074123927771226[19] = 0.0;
   out_869074123927771226[20] = 1.0;
   out_869074123927771226[21] = 0.0;
   out_869074123927771226[22] = 0.0;
   out_869074123927771226[23] = 0.0;
   out_869074123927771226[24] = 0.0;
   out_869074123927771226[25] = 0.0;
   out_869074123927771226[26] = 0.0;
   out_869074123927771226[27] = 0.0;
   out_869074123927771226[28] = 0.0;
   out_869074123927771226[29] = 0.0;
   out_869074123927771226[30] = 1.0;
   out_869074123927771226[31] = 0.0;
   out_869074123927771226[32] = 0.0;
   out_869074123927771226[33] = 0.0;
   out_869074123927771226[34] = 0.0;
   out_869074123927771226[35] = 0.0;
   out_869074123927771226[36] = 0.0;
   out_869074123927771226[37] = 0.0;
   out_869074123927771226[38] = 0.0;
   out_869074123927771226[39] = 0.0;
   out_869074123927771226[40] = 1.0;
   out_869074123927771226[41] = 0.0;
   out_869074123927771226[42] = 0.0;
   out_869074123927771226[43] = 0.0;
   out_869074123927771226[44] = 0.0;
   out_869074123927771226[45] = 0.0;
   out_869074123927771226[46] = 0.0;
   out_869074123927771226[47] = 0.0;
   out_869074123927771226[48] = 0.0;
   out_869074123927771226[49] = 0.0;
   out_869074123927771226[50] = 1.0;
   out_869074123927771226[51] = 0.0;
   out_869074123927771226[52] = 0.0;
   out_869074123927771226[53] = 0.0;
   out_869074123927771226[54] = 0.0;
   out_869074123927771226[55] = 0.0;
   out_869074123927771226[56] = 0.0;
   out_869074123927771226[57] = 0.0;
   out_869074123927771226[58] = 0.0;
   out_869074123927771226[59] = 0.0;
   out_869074123927771226[60] = 1.0;
   out_869074123927771226[61] = 0.0;
   out_869074123927771226[62] = 0.0;
   out_869074123927771226[63] = 0.0;
   out_869074123927771226[64] = 0.0;
   out_869074123927771226[65] = 0.0;
   out_869074123927771226[66] = 0.0;
   out_869074123927771226[67] = 0.0;
   out_869074123927771226[68] = 0.0;
   out_869074123927771226[69] = 0.0;
   out_869074123927771226[70] = 1.0;
   out_869074123927771226[71] = 0.0;
   out_869074123927771226[72] = 0.0;
   out_869074123927771226[73] = 0.0;
   out_869074123927771226[74] = 0.0;
   out_869074123927771226[75] = 0.0;
   out_869074123927771226[76] = 0.0;
   out_869074123927771226[77] = 0.0;
   out_869074123927771226[78] = 0.0;
   out_869074123927771226[79] = 0.0;
   out_869074123927771226[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_5628452011900247867) {
   out_5628452011900247867[0] = state[0];
   out_5628452011900247867[1] = state[1];
   out_5628452011900247867[2] = state[2];
   out_5628452011900247867[3] = state[3];
   out_5628452011900247867[4] = state[4];
   out_5628452011900247867[5] = dt*((-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]))*state[6] - 9.8000000000000007*state[8] + stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*state[1]) + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*state[4])) + state[5];
   out_5628452011900247867[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_5628452011900247867[7] = state[7];
   out_5628452011900247867[8] = state[8];
}
void F_fun(double *state, double dt, double *out_3436205322117192248) {
   out_3436205322117192248[0] = 1;
   out_3436205322117192248[1] = 0;
   out_3436205322117192248[2] = 0;
   out_3436205322117192248[3] = 0;
   out_3436205322117192248[4] = 0;
   out_3436205322117192248[5] = 0;
   out_3436205322117192248[6] = 0;
   out_3436205322117192248[7] = 0;
   out_3436205322117192248[8] = 0;
   out_3436205322117192248[9] = 0;
   out_3436205322117192248[10] = 1;
   out_3436205322117192248[11] = 0;
   out_3436205322117192248[12] = 0;
   out_3436205322117192248[13] = 0;
   out_3436205322117192248[14] = 0;
   out_3436205322117192248[15] = 0;
   out_3436205322117192248[16] = 0;
   out_3436205322117192248[17] = 0;
   out_3436205322117192248[18] = 0;
   out_3436205322117192248[19] = 0;
   out_3436205322117192248[20] = 1;
   out_3436205322117192248[21] = 0;
   out_3436205322117192248[22] = 0;
   out_3436205322117192248[23] = 0;
   out_3436205322117192248[24] = 0;
   out_3436205322117192248[25] = 0;
   out_3436205322117192248[26] = 0;
   out_3436205322117192248[27] = 0;
   out_3436205322117192248[28] = 0;
   out_3436205322117192248[29] = 0;
   out_3436205322117192248[30] = 1;
   out_3436205322117192248[31] = 0;
   out_3436205322117192248[32] = 0;
   out_3436205322117192248[33] = 0;
   out_3436205322117192248[34] = 0;
   out_3436205322117192248[35] = 0;
   out_3436205322117192248[36] = 0;
   out_3436205322117192248[37] = 0;
   out_3436205322117192248[38] = 0;
   out_3436205322117192248[39] = 0;
   out_3436205322117192248[40] = 1;
   out_3436205322117192248[41] = 0;
   out_3436205322117192248[42] = 0;
   out_3436205322117192248[43] = 0;
   out_3436205322117192248[44] = 0;
   out_3436205322117192248[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/(mass*state[1]) + (-stiffness_front - stiffness_rear)*state[5]/(mass*state[4]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/(mass*state[4]));
   out_3436205322117192248[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*pow(state[1], 2));
   out_3436205322117192248[47] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_3436205322117192248[48] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_3436205322117192248[49] = dt*((-1 - (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*pow(state[4], 2)))*state[6] - (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*pow(state[4], 2)));
   out_3436205322117192248[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/(mass*state[4]) + 1;
   out_3436205322117192248[51] = dt*(-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]));
   out_3436205322117192248[52] = dt*stiffness_front*state[0]/(mass*state[1]);
   out_3436205322117192248[53] = -9.8000000000000007*dt;
   out_3436205322117192248[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_3436205322117192248[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_3436205322117192248[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3436205322117192248[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3436205322117192248[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_3436205322117192248[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_3436205322117192248[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_3436205322117192248[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3436205322117192248[62] = 0;
   out_3436205322117192248[63] = 0;
   out_3436205322117192248[64] = 0;
   out_3436205322117192248[65] = 0;
   out_3436205322117192248[66] = 0;
   out_3436205322117192248[67] = 0;
   out_3436205322117192248[68] = 0;
   out_3436205322117192248[69] = 0;
   out_3436205322117192248[70] = 1;
   out_3436205322117192248[71] = 0;
   out_3436205322117192248[72] = 0;
   out_3436205322117192248[73] = 0;
   out_3436205322117192248[74] = 0;
   out_3436205322117192248[75] = 0;
   out_3436205322117192248[76] = 0;
   out_3436205322117192248[77] = 0;
   out_3436205322117192248[78] = 0;
   out_3436205322117192248[79] = 0;
   out_3436205322117192248[80] = 1;
}
void h_25(double *state, double *unused, double *out_2967394112521917607) {
   out_2967394112521917607[0] = state[6];
}
void H_25(double *state, double *unused, double *out_1374408566128067938) {
   out_1374408566128067938[0] = 0;
   out_1374408566128067938[1] = 0;
   out_1374408566128067938[2] = 0;
   out_1374408566128067938[3] = 0;
   out_1374408566128067938[4] = 0;
   out_1374408566128067938[5] = 0;
   out_1374408566128067938[6] = 1;
   out_1374408566128067938[7] = 0;
   out_1374408566128067938[8] = 0;
}
void h_24(double *state, double *unused, double *out_1921634987834026850) {
   out_1921634987834026850[0] = state[4];
   out_1921634987834026850[1] = state[5];
}
void H_24(double *state, double *unused, double *out_903951084084729214) {
   out_903951084084729214[0] = 0;
   out_903951084084729214[1] = 0;
   out_903951084084729214[2] = 0;
   out_903951084084729214[3] = 0;
   out_903951084084729214[4] = 1;
   out_903951084084729214[5] = 0;
   out_903951084084729214[6] = 0;
   out_903951084084729214[7] = 0;
   out_903951084084729214[8] = 0;
   out_903951084084729214[9] = 0;
   out_903951084084729214[10] = 0;
   out_903951084084729214[11] = 0;
   out_903951084084729214[12] = 0;
   out_903951084084729214[13] = 0;
   out_903951084084729214[14] = 1;
   out_903951084084729214[15] = 0;
   out_903951084084729214[16] = 0;
   out_903951084084729214[17] = 0;
}
void h_30(double *state, double *unused, double *out_3620433813954377556) {
   out_3620433813954377556[0] = state[4];
}
void H_30(double *state, double *unused, double *out_1245069618984827868) {
   out_1245069618984827868[0] = 0;
   out_1245069618984827868[1] = 0;
   out_1245069618984827868[2] = 0;
   out_1245069618984827868[3] = 0;
   out_1245069618984827868[4] = 1;
   out_1245069618984827868[5] = 0;
   out_1245069618984827868[6] = 0;
   out_1245069618984827868[7] = 0;
   out_1245069618984827868[8] = 0;
}
void h_26(double *state, double *unused, double *out_8570485537796126806) {
   out_8570485537796126806[0] = state[7];
}
void H_26(double *state, double *unused, double *out_2367094752745988286) {
   out_2367094752745988286[0] = 0;
   out_2367094752745988286[1] = 0;
   out_2367094752745988286[2] = 0;
   out_2367094752745988286[3] = 0;
   out_2367094752745988286[4] = 0;
   out_2367094752745988286[5] = 0;
   out_2367094752745988286[6] = 0;
   out_2367094752745988286[7] = 1;
   out_2367094752745988286[8] = 0;
}
void h_27(double *state, double *unused, double *out_2139844279670960788) {
   out_2139844279670960788[0] = state[3];
}
void H_27(double *state, double *unused, double *out_929693692815597043) {
   out_929693692815597043[0] = 0;
   out_929693692815597043[1] = 0;
   out_929693692815597043[2] = 0;
   out_929693692815597043[3] = 1;
   out_929693692815597043[4] = 0;
   out_929693692815597043[5] = 0;
   out_929693692815597043[6] = 0;
   out_929693692815597043[7] = 0;
   out_929693692815597043[8] = 0;
}
void h_29(double *state, double *unused, double *out_8622107081615223201) {
   out_8622107081615223201[0] = state[1];
}
void H_29(double *state, double *unused, double *out_1755300963299220052) {
   out_1755300963299220052[0] = 0;
   out_1755300963299220052[1] = 1;
   out_1755300963299220052[2] = 0;
   out_1755300963299220052[3] = 0;
   out_1755300963299220052[4] = 0;
   out_1755300963299220052[5] = 0;
   out_1755300963299220052[6] = 0;
   out_1755300963299220052[7] = 0;
   out_1755300963299220052[8] = 0;
}
void h_28(double *state, double *unused, double *out_6656465184595036352) {
   out_6656465184595036352[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3718931234864546303) {
   out_3718931234864546303[0] = 1;
   out_3718931234864546303[1] = 0;
   out_3718931234864546303[2] = 0;
   out_3718931234864546303[3] = 0;
   out_3718931234864546303[4] = 0;
   out_3718931234864546303[5] = 0;
   out_3718931234864546303[6] = 0;
   out_3718931234864546303[7] = 0;
   out_3718931234864546303[8] = 0;
}
void h_31(double *state, double *unused, double *out_6604843640775939957) {
   out_6604843640775939957[0] = state[8];
}
void H_31(double *state, double *unused, double *out_1405054528005028366) {
   out_1405054528005028366[0] = 0;
   out_1405054528005028366[1] = 0;
   out_1405054528005028366[2] = 0;
   out_1405054528005028366[3] = 0;
   out_1405054528005028366[4] = 0;
   out_1405054528005028366[5] = 0;
   out_1405054528005028366[6] = 0;
   out_1405054528005028366[7] = 0;
   out_1405054528005028366[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_2016754466856318538) {
  err_fun(nom_x, delta_x, out_2016754466856318538);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_23007466546254175) {
  inv_err_fun(nom_x, true_x, out_23007466546254175);
}
void car_H_mod_fun(double *state, double *out_869074123927771226) {
  H_mod_fun(state, out_869074123927771226);
}
void car_f_fun(double *state, double dt, double *out_5628452011900247867) {
  f_fun(state,  dt, out_5628452011900247867);
}
void car_F_fun(double *state, double dt, double *out_3436205322117192248) {
  F_fun(state,  dt, out_3436205322117192248);
}
void car_h_25(double *state, double *unused, double *out_2967394112521917607) {
  h_25(state, unused, out_2967394112521917607);
}
void car_H_25(double *state, double *unused, double *out_1374408566128067938) {
  H_25(state, unused, out_1374408566128067938);
}
void car_h_24(double *state, double *unused, double *out_1921634987834026850) {
  h_24(state, unused, out_1921634987834026850);
}
void car_H_24(double *state, double *unused, double *out_903951084084729214) {
  H_24(state, unused, out_903951084084729214);
}
void car_h_30(double *state, double *unused, double *out_3620433813954377556) {
  h_30(state, unused, out_3620433813954377556);
}
void car_H_30(double *state, double *unused, double *out_1245069618984827868) {
  H_30(state, unused, out_1245069618984827868);
}
void car_h_26(double *state, double *unused, double *out_8570485537796126806) {
  h_26(state, unused, out_8570485537796126806);
}
void car_H_26(double *state, double *unused, double *out_2367094752745988286) {
  H_26(state, unused, out_2367094752745988286);
}
void car_h_27(double *state, double *unused, double *out_2139844279670960788) {
  h_27(state, unused, out_2139844279670960788);
}
void car_H_27(double *state, double *unused, double *out_929693692815597043) {
  H_27(state, unused, out_929693692815597043);
}
void car_h_29(double *state, double *unused, double *out_8622107081615223201) {
  h_29(state, unused, out_8622107081615223201);
}
void car_H_29(double *state, double *unused, double *out_1755300963299220052) {
  H_29(state, unused, out_1755300963299220052);
}
void car_h_28(double *state, double *unused, double *out_6656465184595036352) {
  h_28(state, unused, out_6656465184595036352);
}
void car_H_28(double *state, double *unused, double *out_3718931234864546303) {
  H_28(state, unused, out_3718931234864546303);
}
void car_h_31(double *state, double *unused, double *out_6604843640775939957) {
  h_31(state, unused, out_6604843640775939957);
}
void car_H_31(double *state, double *unused, double *out_1405054528005028366) {
  H_31(state, unused, out_1405054528005028366);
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
