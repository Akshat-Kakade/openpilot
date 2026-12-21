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
void car_err_fun(double *nom_x, double *delta_x, double *out_4164251573650916384);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6163349545713737555);
void car_H_mod_fun(double *state, double *out_6215166571990119875);
void car_f_fun(double *state, double dt, double *out_4976152799976992723);
void car_F_fun(double *state, double dt, double *out_248466430508248634);
void car_h_25(double *state, double *unused, double *out_4054552198520086861);
void car_H_25(double *state, double *unused, double *out_3038389275807194504);
void car_h_24(double *state, double *unused, double *out_4422698048435766020);
void car_H_24(double *state, double *unused, double *out_1708120051159314530);
void car_h_30(double *state, double *unused, double *out_1503074637818854949);
void car_H_30(double *state, double *unused, double *out_5556722234314443131);
void car_h_26(double *state, double *unused, double *out_1772773174928601640);
void car_H_26(double *state, double *unused, double *out_703114043066861720);
void car_h_27(double *state, double *unused, double *out_5595882410923467615);
void car_H_27(double *state, double *unused, double *out_7780316305498386348);
void car_h_29(double *state, double *unused, double *out_5753069079274596760);
void car_H_29(double *state, double *unused, double *out_6066953578628835315);
void car_h_28(double *state, double *unused, double *out_5415718228357383188);
void car_H_28(double *state, double *unused, double *out_984554561559304741);
void car_h_31(double *state, double *unused, double *out_192868722091585209);
void car_H_31(double *state, double *unused, double *out_3069035237684154932);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}