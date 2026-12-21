#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_4071983497605841298);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6377140991684214688);
void pose_H_mod_fun(double *state, double *out_7748218023226193253);
void pose_f_fun(double *state, double dt, double *out_8085091648460871539);
void pose_F_fun(double *state, double dt, double *out_3595052572760809885);
void pose_h_4(double *state, double *unused, double *out_1930858472369212798);
void pose_H_4(double *state, double *unused, double *out_8946165505109091357);
void pose_h_10(double *state, double *unused, double *out_8243571029602534059);
void pose_H_10(double *state, double *unused, double *out_6374356987050722121);
void pose_h_13(double *state, double *unused, double *out_5808400492251389865);
void pose_H_13(double *state, double *unused, double *out_6288304743268127458);
void pose_h_14(double *state, double *unused, double *out_3334762136198443568);
void pose_H_14(double *state, double *unused, double *out_5863377072813719061);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}