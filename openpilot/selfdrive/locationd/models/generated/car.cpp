#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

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
void err_fun(double *nom_x, double *delta_x, double *out_4164251573650916384) {
   out_4164251573650916384[0] = delta_x[0] + nom_x[0];
   out_4164251573650916384[1] = delta_x[1] + nom_x[1];
   out_4164251573650916384[2] = delta_x[2] + nom_x[2];
   out_4164251573650916384[3] = delta_x[3] + nom_x[3];
   out_4164251573650916384[4] = delta_x[4] + nom_x[4];
   out_4164251573650916384[5] = delta_x[5] + nom_x[5];
   out_4164251573650916384[6] = delta_x[6] + nom_x[6];
   out_4164251573650916384[7] = delta_x[7] + nom_x[7];
   out_4164251573650916384[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6163349545713737555) {
   out_6163349545713737555[0] = -nom_x[0] + true_x[0];
   out_6163349545713737555[1] = -nom_x[1] + true_x[1];
   out_6163349545713737555[2] = -nom_x[2] + true_x[2];
   out_6163349545713737555[3] = -nom_x[3] + true_x[3];
   out_6163349545713737555[4] = -nom_x[4] + true_x[4];
   out_6163349545713737555[5] = -nom_x[5] + true_x[5];
   out_6163349545713737555[6] = -nom_x[6] + true_x[6];
   out_6163349545713737555[7] = -nom_x[7] + true_x[7];
   out_6163349545713737555[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6215166571990119875) {
   out_6215166571990119875[0] = 1.0;
   out_6215166571990119875[1] = 0.0;
   out_6215166571990119875[2] = 0.0;
   out_6215166571990119875[3] = 0.0;
   out_6215166571990119875[4] = 0.0;
   out_6215166571990119875[5] = 0.0;
   out_6215166571990119875[6] = 0.0;
   out_6215166571990119875[7] = 0.0;
   out_6215166571990119875[8] = 0.0;
   out_6215166571990119875[9] = 0.0;
   out_6215166571990119875[10] = 1.0;
   out_6215166571990119875[11] = 0.0;
   out_6215166571990119875[12] = 0.0;
   out_6215166571990119875[13] = 0.0;
   out_6215166571990119875[14] = 0.0;
   out_6215166571990119875[15] = 0.0;
   out_6215166571990119875[16] = 0.0;
   out_6215166571990119875[17] = 0.0;
   out_6215166571990119875[18] = 0.0;
   out_6215166571990119875[19] = 0.0;
   out_6215166571990119875[20] = 1.0;
   out_6215166571990119875[21] = 0.0;
   out_6215166571990119875[22] = 0.0;
   out_6215166571990119875[23] = 0.0;
   out_6215166571990119875[24] = 0.0;
   out_6215166571990119875[25] = 0.0;
   out_6215166571990119875[26] = 0.0;
   out_6215166571990119875[27] = 0.0;
   out_6215166571990119875[28] = 0.0;
   out_6215166571990119875[29] = 0.0;
   out_6215166571990119875[30] = 1.0;
   out_6215166571990119875[31] = 0.0;
   out_6215166571990119875[32] = 0.0;
   out_6215166571990119875[33] = 0.0;
   out_6215166571990119875[34] = 0.0;
   out_6215166571990119875[35] = 0.0;
   out_6215166571990119875[36] = 0.0;
   out_6215166571990119875[37] = 0.0;
   out_6215166571990119875[38] = 0.0;
   out_6215166571990119875[39] = 0.0;
   out_6215166571990119875[40] = 1.0;
   out_6215166571990119875[41] = 0.0;
   out_6215166571990119875[42] = 0.0;
   out_6215166571990119875[43] = 0.0;
   out_6215166571990119875[44] = 0.0;
   out_6215166571990119875[45] = 0.0;
   out_6215166571990119875[46] = 0.0;
   out_6215166571990119875[47] = 0.0;
   out_6215166571990119875[48] = 0.0;
   out_6215166571990119875[49] = 0.0;
   out_6215166571990119875[50] = 1.0;
   out_6215166571990119875[51] = 0.0;
   out_6215166571990119875[52] = 0.0;
   out_6215166571990119875[53] = 0.0;
   out_6215166571990119875[54] = 0.0;
   out_6215166571990119875[55] = 0.0;
   out_6215166571990119875[56] = 0.0;
   out_6215166571990119875[57] = 0.0;
   out_6215166571990119875[58] = 0.0;
   out_6215166571990119875[59] = 0.0;
   out_6215166571990119875[60] = 1.0;
   out_6215166571990119875[61] = 0.0;
   out_6215166571990119875[62] = 0.0;
   out_6215166571990119875[63] = 0.0;
   out_6215166571990119875[64] = 0.0;
   out_6215166571990119875[65] = 0.0;
   out_6215166571990119875[66] = 0.0;
   out_6215166571990119875[67] = 0.0;
   out_6215166571990119875[68] = 0.0;
   out_6215166571990119875[69] = 0.0;
   out_6215166571990119875[70] = 1.0;
   out_6215166571990119875[71] = 0.0;
   out_6215166571990119875[72] = 0.0;
   out_6215166571990119875[73] = 0.0;
   out_6215166571990119875[74] = 0.0;
   out_6215166571990119875[75] = 0.0;
   out_6215166571990119875[76] = 0.0;
   out_6215166571990119875[77] = 0.0;
   out_6215166571990119875[78] = 0.0;
   out_6215166571990119875[79] = 0.0;
   out_6215166571990119875[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_4976152799976992723) {
   out_4976152799976992723[0] = state[0];
   out_4976152799976992723[1] = state[1];
   out_4976152799976992723[2] = state[2];
   out_4976152799976992723[3] = state[3];
   out_4976152799976992723[4] = state[4];
   out_4976152799976992723[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_4976152799976992723[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_4976152799976992723[7] = state[7];
   out_4976152799976992723[8] = state[8];
}
void F_fun(double *state, double dt, double *out_248466430508248634) {
   out_248466430508248634[0] = 1;
   out_248466430508248634[1] = 0;
   out_248466430508248634[2] = 0;
   out_248466430508248634[3] = 0;
   out_248466430508248634[4] = 0;
   out_248466430508248634[5] = 0;
   out_248466430508248634[6] = 0;
   out_248466430508248634[7] = 0;
   out_248466430508248634[8] = 0;
   out_248466430508248634[9] = 0;
   out_248466430508248634[10] = 1;
   out_248466430508248634[11] = 0;
   out_248466430508248634[12] = 0;
   out_248466430508248634[13] = 0;
   out_248466430508248634[14] = 0;
   out_248466430508248634[15] = 0;
   out_248466430508248634[16] = 0;
   out_248466430508248634[17] = 0;
   out_248466430508248634[18] = 0;
   out_248466430508248634[19] = 0;
   out_248466430508248634[20] = 1;
   out_248466430508248634[21] = 0;
   out_248466430508248634[22] = 0;
   out_248466430508248634[23] = 0;
   out_248466430508248634[24] = 0;
   out_248466430508248634[25] = 0;
   out_248466430508248634[26] = 0;
   out_248466430508248634[27] = 0;
   out_248466430508248634[28] = 0;
   out_248466430508248634[29] = 0;
   out_248466430508248634[30] = 1;
   out_248466430508248634[31] = 0;
   out_248466430508248634[32] = 0;
   out_248466430508248634[33] = 0;
   out_248466430508248634[34] = 0;
   out_248466430508248634[35] = 0;
   out_248466430508248634[36] = 0;
   out_248466430508248634[37] = 0;
   out_248466430508248634[38] = 0;
   out_248466430508248634[39] = 0;
   out_248466430508248634[40] = 1;
   out_248466430508248634[41] = 0;
   out_248466430508248634[42] = 0;
   out_248466430508248634[43] = 0;
   out_248466430508248634[44] = 0;
   out_248466430508248634[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_248466430508248634[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_248466430508248634[47] = -dt*stiffness_front*state[0]/state[1];
   out_248466430508248634[48] = -dt*stiffness_front*state[0]/state[1];
   out_248466430508248634[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_248466430508248634[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_248466430508248634[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_248466430508248634[52] = dt*stiffness_front*state[0]/state[1];
   out_248466430508248634[53] = -9.8100000000000005*dt;
   out_248466430508248634[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_248466430508248634[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_248466430508248634[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_248466430508248634[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_248466430508248634[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_248466430508248634[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_248466430508248634[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_248466430508248634[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_248466430508248634[62] = 0;
   out_248466430508248634[63] = 0;
   out_248466430508248634[64] = 0;
   out_248466430508248634[65] = 0;
   out_248466430508248634[66] = 0;
   out_248466430508248634[67] = 0;
   out_248466430508248634[68] = 0;
   out_248466430508248634[69] = 0;
   out_248466430508248634[70] = 1;
   out_248466430508248634[71] = 0;
   out_248466430508248634[72] = 0;
   out_248466430508248634[73] = 0;
   out_248466430508248634[74] = 0;
   out_248466430508248634[75] = 0;
   out_248466430508248634[76] = 0;
   out_248466430508248634[77] = 0;
   out_248466430508248634[78] = 0;
   out_248466430508248634[79] = 0;
   out_248466430508248634[80] = 1;
}
void h_25(double *state, double *unused, double *out_4054552198520086861) {
   out_4054552198520086861[0] = state[6];
}
void H_25(double *state, double *unused, double *out_3038389275807194504) {
   out_3038389275807194504[0] = 0;
   out_3038389275807194504[1] = 0;
   out_3038389275807194504[2] = 0;
   out_3038389275807194504[3] = 0;
   out_3038389275807194504[4] = 0;
   out_3038389275807194504[5] = 0;
   out_3038389275807194504[6] = 1;
   out_3038389275807194504[7] = 0;
   out_3038389275807194504[8] = 0;
}
void h_24(double *state, double *unused, double *out_4422698048435766020) {
   out_4422698048435766020[0] = state[4];
   out_4422698048435766020[1] = state[5];
}
void H_24(double *state, double *unused, double *out_1708120051159314530) {
   out_1708120051159314530[0] = 0;
   out_1708120051159314530[1] = 0;
   out_1708120051159314530[2] = 0;
   out_1708120051159314530[3] = 0;
   out_1708120051159314530[4] = 1;
   out_1708120051159314530[5] = 0;
   out_1708120051159314530[6] = 0;
   out_1708120051159314530[7] = 0;
   out_1708120051159314530[8] = 0;
   out_1708120051159314530[9] = 0;
   out_1708120051159314530[10] = 0;
   out_1708120051159314530[11] = 0;
   out_1708120051159314530[12] = 0;
   out_1708120051159314530[13] = 0;
   out_1708120051159314530[14] = 1;
   out_1708120051159314530[15] = 0;
   out_1708120051159314530[16] = 0;
   out_1708120051159314530[17] = 0;
}
void h_30(double *state, double *unused, double *out_1503074637818854949) {
   out_1503074637818854949[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5556722234314443131) {
   out_5556722234314443131[0] = 0;
   out_5556722234314443131[1] = 0;
   out_5556722234314443131[2] = 0;
   out_5556722234314443131[3] = 0;
   out_5556722234314443131[4] = 1;
   out_5556722234314443131[5] = 0;
   out_5556722234314443131[6] = 0;
   out_5556722234314443131[7] = 0;
   out_5556722234314443131[8] = 0;
}
void h_26(double *state, double *unused, double *out_1772773174928601640) {
   out_1772773174928601640[0] = state[7];
}
void H_26(double *state, double *unused, double *out_703114043066861720) {
   out_703114043066861720[0] = 0;
   out_703114043066861720[1] = 0;
   out_703114043066861720[2] = 0;
   out_703114043066861720[3] = 0;
   out_703114043066861720[4] = 0;
   out_703114043066861720[5] = 0;
   out_703114043066861720[6] = 0;
   out_703114043066861720[7] = 1;
   out_703114043066861720[8] = 0;
}
void h_27(double *state, double *unused, double *out_5595882410923467615) {
   out_5595882410923467615[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7780316305498386348) {
   out_7780316305498386348[0] = 0;
   out_7780316305498386348[1] = 0;
   out_7780316305498386348[2] = 0;
   out_7780316305498386348[3] = 1;
   out_7780316305498386348[4] = 0;
   out_7780316305498386348[5] = 0;
   out_7780316305498386348[6] = 0;
   out_7780316305498386348[7] = 0;
   out_7780316305498386348[8] = 0;
}
void h_29(double *state, double *unused, double *out_5753069079274596760) {
   out_5753069079274596760[0] = state[1];
}
void H_29(double *state, double *unused, double *out_6066953578628835315) {
   out_6066953578628835315[0] = 0;
   out_6066953578628835315[1] = 1;
   out_6066953578628835315[2] = 0;
   out_6066953578628835315[3] = 0;
   out_6066953578628835315[4] = 0;
   out_6066953578628835315[5] = 0;
   out_6066953578628835315[6] = 0;
   out_6066953578628835315[7] = 0;
   out_6066953578628835315[8] = 0;
}
void h_28(double *state, double *unused, double *out_5415718228357383188) {
   out_5415718228357383188[0] = state[0];
}
void H_28(double *state, double *unused, double *out_984554561559304741) {
   out_984554561559304741[0] = 1;
   out_984554561559304741[1] = 0;
   out_984554561559304741[2] = 0;
   out_984554561559304741[3] = 0;
   out_984554561559304741[4] = 0;
   out_984554561559304741[5] = 0;
   out_984554561559304741[6] = 0;
   out_984554561559304741[7] = 0;
   out_984554561559304741[8] = 0;
}
void h_31(double *state, double *unused, double *out_192868722091585209) {
   out_192868722091585209[0] = state[8];
}
void H_31(double *state, double *unused, double *out_3069035237684154932) {
   out_3069035237684154932[0] = 0;
   out_3069035237684154932[1] = 0;
   out_3069035237684154932[2] = 0;
   out_3069035237684154932[3] = 0;
   out_3069035237684154932[4] = 0;
   out_3069035237684154932[5] = 0;
   out_3069035237684154932[6] = 0;
   out_3069035237684154932[7] = 0;
   out_3069035237684154932[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4164251573650916384) {
  err_fun(nom_x, delta_x, out_4164251573650916384);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6163349545713737555) {
  inv_err_fun(nom_x, true_x, out_6163349545713737555);
}
void car_H_mod_fun(double *state, double *out_6215166571990119875) {
  H_mod_fun(state, out_6215166571990119875);
}
void car_f_fun(double *state, double dt, double *out_4976152799976992723) {
  f_fun(state,  dt, out_4976152799976992723);
}
void car_F_fun(double *state, double dt, double *out_248466430508248634) {
  F_fun(state,  dt, out_248466430508248634);
}
void car_h_25(double *state, double *unused, double *out_4054552198520086861) {
  h_25(state, unused, out_4054552198520086861);
}
void car_H_25(double *state, double *unused, double *out_3038389275807194504) {
  H_25(state, unused, out_3038389275807194504);
}
void car_h_24(double *state, double *unused, double *out_4422698048435766020) {
  h_24(state, unused, out_4422698048435766020);
}
void car_H_24(double *state, double *unused, double *out_1708120051159314530) {
  H_24(state, unused, out_1708120051159314530);
}
void car_h_30(double *state, double *unused, double *out_1503074637818854949) {
  h_30(state, unused, out_1503074637818854949);
}
void car_H_30(double *state, double *unused, double *out_5556722234314443131) {
  H_30(state, unused, out_5556722234314443131);
}
void car_h_26(double *state, double *unused, double *out_1772773174928601640) {
  h_26(state, unused, out_1772773174928601640);
}
void car_H_26(double *state, double *unused, double *out_703114043066861720) {
  H_26(state, unused, out_703114043066861720);
}
void car_h_27(double *state, double *unused, double *out_5595882410923467615) {
  h_27(state, unused, out_5595882410923467615);
}
void car_H_27(double *state, double *unused, double *out_7780316305498386348) {
  H_27(state, unused, out_7780316305498386348);
}
void car_h_29(double *state, double *unused, double *out_5753069079274596760) {
  h_29(state, unused, out_5753069079274596760);
}
void car_H_29(double *state, double *unused, double *out_6066953578628835315) {
  H_29(state, unused, out_6066953578628835315);
}
void car_h_28(double *state, double *unused, double *out_5415718228357383188) {
  h_28(state, unused, out_5415718228357383188);
}
void car_H_28(double *state, double *unused, double *out_984554561559304741) {
  H_28(state, unused, out_984554561559304741);
}
void car_h_31(double *state, double *unused, double *out_192868722091585209) {
  h_31(state, unused, out_192868722091585209);
}
void car_H_31(double *state, double *unused, double *out_3069035237684154932) {
  H_31(state, unused, out_3069035237684154932);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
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
