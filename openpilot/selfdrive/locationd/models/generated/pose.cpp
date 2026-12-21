#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_4071983497605841298) {
   out_4071983497605841298[0] = delta_x[0] + nom_x[0];
   out_4071983497605841298[1] = delta_x[1] + nom_x[1];
   out_4071983497605841298[2] = delta_x[2] + nom_x[2];
   out_4071983497605841298[3] = delta_x[3] + nom_x[3];
   out_4071983497605841298[4] = delta_x[4] + nom_x[4];
   out_4071983497605841298[5] = delta_x[5] + nom_x[5];
   out_4071983497605841298[6] = delta_x[6] + nom_x[6];
   out_4071983497605841298[7] = delta_x[7] + nom_x[7];
   out_4071983497605841298[8] = delta_x[8] + nom_x[8];
   out_4071983497605841298[9] = delta_x[9] + nom_x[9];
   out_4071983497605841298[10] = delta_x[10] + nom_x[10];
   out_4071983497605841298[11] = delta_x[11] + nom_x[11];
   out_4071983497605841298[12] = delta_x[12] + nom_x[12];
   out_4071983497605841298[13] = delta_x[13] + nom_x[13];
   out_4071983497605841298[14] = delta_x[14] + nom_x[14];
   out_4071983497605841298[15] = delta_x[15] + nom_x[15];
   out_4071983497605841298[16] = delta_x[16] + nom_x[16];
   out_4071983497605841298[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6377140991684214688) {
   out_6377140991684214688[0] = -nom_x[0] + true_x[0];
   out_6377140991684214688[1] = -nom_x[1] + true_x[1];
   out_6377140991684214688[2] = -nom_x[2] + true_x[2];
   out_6377140991684214688[3] = -nom_x[3] + true_x[3];
   out_6377140991684214688[4] = -nom_x[4] + true_x[4];
   out_6377140991684214688[5] = -nom_x[5] + true_x[5];
   out_6377140991684214688[6] = -nom_x[6] + true_x[6];
   out_6377140991684214688[7] = -nom_x[7] + true_x[7];
   out_6377140991684214688[8] = -nom_x[8] + true_x[8];
   out_6377140991684214688[9] = -nom_x[9] + true_x[9];
   out_6377140991684214688[10] = -nom_x[10] + true_x[10];
   out_6377140991684214688[11] = -nom_x[11] + true_x[11];
   out_6377140991684214688[12] = -nom_x[12] + true_x[12];
   out_6377140991684214688[13] = -nom_x[13] + true_x[13];
   out_6377140991684214688[14] = -nom_x[14] + true_x[14];
   out_6377140991684214688[15] = -nom_x[15] + true_x[15];
   out_6377140991684214688[16] = -nom_x[16] + true_x[16];
   out_6377140991684214688[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_7748218023226193253) {
   out_7748218023226193253[0] = 1.0;
   out_7748218023226193253[1] = 0.0;
   out_7748218023226193253[2] = 0.0;
   out_7748218023226193253[3] = 0.0;
   out_7748218023226193253[4] = 0.0;
   out_7748218023226193253[5] = 0.0;
   out_7748218023226193253[6] = 0.0;
   out_7748218023226193253[7] = 0.0;
   out_7748218023226193253[8] = 0.0;
   out_7748218023226193253[9] = 0.0;
   out_7748218023226193253[10] = 0.0;
   out_7748218023226193253[11] = 0.0;
   out_7748218023226193253[12] = 0.0;
   out_7748218023226193253[13] = 0.0;
   out_7748218023226193253[14] = 0.0;
   out_7748218023226193253[15] = 0.0;
   out_7748218023226193253[16] = 0.0;
   out_7748218023226193253[17] = 0.0;
   out_7748218023226193253[18] = 0.0;
   out_7748218023226193253[19] = 1.0;
   out_7748218023226193253[20] = 0.0;
   out_7748218023226193253[21] = 0.0;
   out_7748218023226193253[22] = 0.0;
   out_7748218023226193253[23] = 0.0;
   out_7748218023226193253[24] = 0.0;
   out_7748218023226193253[25] = 0.0;
   out_7748218023226193253[26] = 0.0;
   out_7748218023226193253[27] = 0.0;
   out_7748218023226193253[28] = 0.0;
   out_7748218023226193253[29] = 0.0;
   out_7748218023226193253[30] = 0.0;
   out_7748218023226193253[31] = 0.0;
   out_7748218023226193253[32] = 0.0;
   out_7748218023226193253[33] = 0.0;
   out_7748218023226193253[34] = 0.0;
   out_7748218023226193253[35] = 0.0;
   out_7748218023226193253[36] = 0.0;
   out_7748218023226193253[37] = 0.0;
   out_7748218023226193253[38] = 1.0;
   out_7748218023226193253[39] = 0.0;
   out_7748218023226193253[40] = 0.0;
   out_7748218023226193253[41] = 0.0;
   out_7748218023226193253[42] = 0.0;
   out_7748218023226193253[43] = 0.0;
   out_7748218023226193253[44] = 0.0;
   out_7748218023226193253[45] = 0.0;
   out_7748218023226193253[46] = 0.0;
   out_7748218023226193253[47] = 0.0;
   out_7748218023226193253[48] = 0.0;
   out_7748218023226193253[49] = 0.0;
   out_7748218023226193253[50] = 0.0;
   out_7748218023226193253[51] = 0.0;
   out_7748218023226193253[52] = 0.0;
   out_7748218023226193253[53] = 0.0;
   out_7748218023226193253[54] = 0.0;
   out_7748218023226193253[55] = 0.0;
   out_7748218023226193253[56] = 0.0;
   out_7748218023226193253[57] = 1.0;
   out_7748218023226193253[58] = 0.0;
   out_7748218023226193253[59] = 0.0;
   out_7748218023226193253[60] = 0.0;
   out_7748218023226193253[61] = 0.0;
   out_7748218023226193253[62] = 0.0;
   out_7748218023226193253[63] = 0.0;
   out_7748218023226193253[64] = 0.0;
   out_7748218023226193253[65] = 0.0;
   out_7748218023226193253[66] = 0.0;
   out_7748218023226193253[67] = 0.0;
   out_7748218023226193253[68] = 0.0;
   out_7748218023226193253[69] = 0.0;
   out_7748218023226193253[70] = 0.0;
   out_7748218023226193253[71] = 0.0;
   out_7748218023226193253[72] = 0.0;
   out_7748218023226193253[73] = 0.0;
   out_7748218023226193253[74] = 0.0;
   out_7748218023226193253[75] = 0.0;
   out_7748218023226193253[76] = 1.0;
   out_7748218023226193253[77] = 0.0;
   out_7748218023226193253[78] = 0.0;
   out_7748218023226193253[79] = 0.0;
   out_7748218023226193253[80] = 0.0;
   out_7748218023226193253[81] = 0.0;
   out_7748218023226193253[82] = 0.0;
   out_7748218023226193253[83] = 0.0;
   out_7748218023226193253[84] = 0.0;
   out_7748218023226193253[85] = 0.0;
   out_7748218023226193253[86] = 0.0;
   out_7748218023226193253[87] = 0.0;
   out_7748218023226193253[88] = 0.0;
   out_7748218023226193253[89] = 0.0;
   out_7748218023226193253[90] = 0.0;
   out_7748218023226193253[91] = 0.0;
   out_7748218023226193253[92] = 0.0;
   out_7748218023226193253[93] = 0.0;
   out_7748218023226193253[94] = 0.0;
   out_7748218023226193253[95] = 1.0;
   out_7748218023226193253[96] = 0.0;
   out_7748218023226193253[97] = 0.0;
   out_7748218023226193253[98] = 0.0;
   out_7748218023226193253[99] = 0.0;
   out_7748218023226193253[100] = 0.0;
   out_7748218023226193253[101] = 0.0;
   out_7748218023226193253[102] = 0.0;
   out_7748218023226193253[103] = 0.0;
   out_7748218023226193253[104] = 0.0;
   out_7748218023226193253[105] = 0.0;
   out_7748218023226193253[106] = 0.0;
   out_7748218023226193253[107] = 0.0;
   out_7748218023226193253[108] = 0.0;
   out_7748218023226193253[109] = 0.0;
   out_7748218023226193253[110] = 0.0;
   out_7748218023226193253[111] = 0.0;
   out_7748218023226193253[112] = 0.0;
   out_7748218023226193253[113] = 0.0;
   out_7748218023226193253[114] = 1.0;
   out_7748218023226193253[115] = 0.0;
   out_7748218023226193253[116] = 0.0;
   out_7748218023226193253[117] = 0.0;
   out_7748218023226193253[118] = 0.0;
   out_7748218023226193253[119] = 0.0;
   out_7748218023226193253[120] = 0.0;
   out_7748218023226193253[121] = 0.0;
   out_7748218023226193253[122] = 0.0;
   out_7748218023226193253[123] = 0.0;
   out_7748218023226193253[124] = 0.0;
   out_7748218023226193253[125] = 0.0;
   out_7748218023226193253[126] = 0.0;
   out_7748218023226193253[127] = 0.0;
   out_7748218023226193253[128] = 0.0;
   out_7748218023226193253[129] = 0.0;
   out_7748218023226193253[130] = 0.0;
   out_7748218023226193253[131] = 0.0;
   out_7748218023226193253[132] = 0.0;
   out_7748218023226193253[133] = 1.0;
   out_7748218023226193253[134] = 0.0;
   out_7748218023226193253[135] = 0.0;
   out_7748218023226193253[136] = 0.0;
   out_7748218023226193253[137] = 0.0;
   out_7748218023226193253[138] = 0.0;
   out_7748218023226193253[139] = 0.0;
   out_7748218023226193253[140] = 0.0;
   out_7748218023226193253[141] = 0.0;
   out_7748218023226193253[142] = 0.0;
   out_7748218023226193253[143] = 0.0;
   out_7748218023226193253[144] = 0.0;
   out_7748218023226193253[145] = 0.0;
   out_7748218023226193253[146] = 0.0;
   out_7748218023226193253[147] = 0.0;
   out_7748218023226193253[148] = 0.0;
   out_7748218023226193253[149] = 0.0;
   out_7748218023226193253[150] = 0.0;
   out_7748218023226193253[151] = 0.0;
   out_7748218023226193253[152] = 1.0;
   out_7748218023226193253[153] = 0.0;
   out_7748218023226193253[154] = 0.0;
   out_7748218023226193253[155] = 0.0;
   out_7748218023226193253[156] = 0.0;
   out_7748218023226193253[157] = 0.0;
   out_7748218023226193253[158] = 0.0;
   out_7748218023226193253[159] = 0.0;
   out_7748218023226193253[160] = 0.0;
   out_7748218023226193253[161] = 0.0;
   out_7748218023226193253[162] = 0.0;
   out_7748218023226193253[163] = 0.0;
   out_7748218023226193253[164] = 0.0;
   out_7748218023226193253[165] = 0.0;
   out_7748218023226193253[166] = 0.0;
   out_7748218023226193253[167] = 0.0;
   out_7748218023226193253[168] = 0.0;
   out_7748218023226193253[169] = 0.0;
   out_7748218023226193253[170] = 0.0;
   out_7748218023226193253[171] = 1.0;
   out_7748218023226193253[172] = 0.0;
   out_7748218023226193253[173] = 0.0;
   out_7748218023226193253[174] = 0.0;
   out_7748218023226193253[175] = 0.0;
   out_7748218023226193253[176] = 0.0;
   out_7748218023226193253[177] = 0.0;
   out_7748218023226193253[178] = 0.0;
   out_7748218023226193253[179] = 0.0;
   out_7748218023226193253[180] = 0.0;
   out_7748218023226193253[181] = 0.0;
   out_7748218023226193253[182] = 0.0;
   out_7748218023226193253[183] = 0.0;
   out_7748218023226193253[184] = 0.0;
   out_7748218023226193253[185] = 0.0;
   out_7748218023226193253[186] = 0.0;
   out_7748218023226193253[187] = 0.0;
   out_7748218023226193253[188] = 0.0;
   out_7748218023226193253[189] = 0.0;
   out_7748218023226193253[190] = 1.0;
   out_7748218023226193253[191] = 0.0;
   out_7748218023226193253[192] = 0.0;
   out_7748218023226193253[193] = 0.0;
   out_7748218023226193253[194] = 0.0;
   out_7748218023226193253[195] = 0.0;
   out_7748218023226193253[196] = 0.0;
   out_7748218023226193253[197] = 0.0;
   out_7748218023226193253[198] = 0.0;
   out_7748218023226193253[199] = 0.0;
   out_7748218023226193253[200] = 0.0;
   out_7748218023226193253[201] = 0.0;
   out_7748218023226193253[202] = 0.0;
   out_7748218023226193253[203] = 0.0;
   out_7748218023226193253[204] = 0.0;
   out_7748218023226193253[205] = 0.0;
   out_7748218023226193253[206] = 0.0;
   out_7748218023226193253[207] = 0.0;
   out_7748218023226193253[208] = 0.0;
   out_7748218023226193253[209] = 1.0;
   out_7748218023226193253[210] = 0.0;
   out_7748218023226193253[211] = 0.0;
   out_7748218023226193253[212] = 0.0;
   out_7748218023226193253[213] = 0.0;
   out_7748218023226193253[214] = 0.0;
   out_7748218023226193253[215] = 0.0;
   out_7748218023226193253[216] = 0.0;
   out_7748218023226193253[217] = 0.0;
   out_7748218023226193253[218] = 0.0;
   out_7748218023226193253[219] = 0.0;
   out_7748218023226193253[220] = 0.0;
   out_7748218023226193253[221] = 0.0;
   out_7748218023226193253[222] = 0.0;
   out_7748218023226193253[223] = 0.0;
   out_7748218023226193253[224] = 0.0;
   out_7748218023226193253[225] = 0.0;
   out_7748218023226193253[226] = 0.0;
   out_7748218023226193253[227] = 0.0;
   out_7748218023226193253[228] = 1.0;
   out_7748218023226193253[229] = 0.0;
   out_7748218023226193253[230] = 0.0;
   out_7748218023226193253[231] = 0.0;
   out_7748218023226193253[232] = 0.0;
   out_7748218023226193253[233] = 0.0;
   out_7748218023226193253[234] = 0.0;
   out_7748218023226193253[235] = 0.0;
   out_7748218023226193253[236] = 0.0;
   out_7748218023226193253[237] = 0.0;
   out_7748218023226193253[238] = 0.0;
   out_7748218023226193253[239] = 0.0;
   out_7748218023226193253[240] = 0.0;
   out_7748218023226193253[241] = 0.0;
   out_7748218023226193253[242] = 0.0;
   out_7748218023226193253[243] = 0.0;
   out_7748218023226193253[244] = 0.0;
   out_7748218023226193253[245] = 0.0;
   out_7748218023226193253[246] = 0.0;
   out_7748218023226193253[247] = 1.0;
   out_7748218023226193253[248] = 0.0;
   out_7748218023226193253[249] = 0.0;
   out_7748218023226193253[250] = 0.0;
   out_7748218023226193253[251] = 0.0;
   out_7748218023226193253[252] = 0.0;
   out_7748218023226193253[253] = 0.0;
   out_7748218023226193253[254] = 0.0;
   out_7748218023226193253[255] = 0.0;
   out_7748218023226193253[256] = 0.0;
   out_7748218023226193253[257] = 0.0;
   out_7748218023226193253[258] = 0.0;
   out_7748218023226193253[259] = 0.0;
   out_7748218023226193253[260] = 0.0;
   out_7748218023226193253[261] = 0.0;
   out_7748218023226193253[262] = 0.0;
   out_7748218023226193253[263] = 0.0;
   out_7748218023226193253[264] = 0.0;
   out_7748218023226193253[265] = 0.0;
   out_7748218023226193253[266] = 1.0;
   out_7748218023226193253[267] = 0.0;
   out_7748218023226193253[268] = 0.0;
   out_7748218023226193253[269] = 0.0;
   out_7748218023226193253[270] = 0.0;
   out_7748218023226193253[271] = 0.0;
   out_7748218023226193253[272] = 0.0;
   out_7748218023226193253[273] = 0.0;
   out_7748218023226193253[274] = 0.0;
   out_7748218023226193253[275] = 0.0;
   out_7748218023226193253[276] = 0.0;
   out_7748218023226193253[277] = 0.0;
   out_7748218023226193253[278] = 0.0;
   out_7748218023226193253[279] = 0.0;
   out_7748218023226193253[280] = 0.0;
   out_7748218023226193253[281] = 0.0;
   out_7748218023226193253[282] = 0.0;
   out_7748218023226193253[283] = 0.0;
   out_7748218023226193253[284] = 0.0;
   out_7748218023226193253[285] = 1.0;
   out_7748218023226193253[286] = 0.0;
   out_7748218023226193253[287] = 0.0;
   out_7748218023226193253[288] = 0.0;
   out_7748218023226193253[289] = 0.0;
   out_7748218023226193253[290] = 0.0;
   out_7748218023226193253[291] = 0.0;
   out_7748218023226193253[292] = 0.0;
   out_7748218023226193253[293] = 0.0;
   out_7748218023226193253[294] = 0.0;
   out_7748218023226193253[295] = 0.0;
   out_7748218023226193253[296] = 0.0;
   out_7748218023226193253[297] = 0.0;
   out_7748218023226193253[298] = 0.0;
   out_7748218023226193253[299] = 0.0;
   out_7748218023226193253[300] = 0.0;
   out_7748218023226193253[301] = 0.0;
   out_7748218023226193253[302] = 0.0;
   out_7748218023226193253[303] = 0.0;
   out_7748218023226193253[304] = 1.0;
   out_7748218023226193253[305] = 0.0;
   out_7748218023226193253[306] = 0.0;
   out_7748218023226193253[307] = 0.0;
   out_7748218023226193253[308] = 0.0;
   out_7748218023226193253[309] = 0.0;
   out_7748218023226193253[310] = 0.0;
   out_7748218023226193253[311] = 0.0;
   out_7748218023226193253[312] = 0.0;
   out_7748218023226193253[313] = 0.0;
   out_7748218023226193253[314] = 0.0;
   out_7748218023226193253[315] = 0.0;
   out_7748218023226193253[316] = 0.0;
   out_7748218023226193253[317] = 0.0;
   out_7748218023226193253[318] = 0.0;
   out_7748218023226193253[319] = 0.0;
   out_7748218023226193253[320] = 0.0;
   out_7748218023226193253[321] = 0.0;
   out_7748218023226193253[322] = 0.0;
   out_7748218023226193253[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8085091648460871539) {
   out_8085091648460871539[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8085091648460871539[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8085091648460871539[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8085091648460871539[3] = dt*state[12] + state[3];
   out_8085091648460871539[4] = dt*state[13] + state[4];
   out_8085091648460871539[5] = dt*state[14] + state[5];
   out_8085091648460871539[6] = state[6];
   out_8085091648460871539[7] = state[7];
   out_8085091648460871539[8] = state[8];
   out_8085091648460871539[9] = state[9];
   out_8085091648460871539[10] = state[10];
   out_8085091648460871539[11] = state[11];
   out_8085091648460871539[12] = state[12];
   out_8085091648460871539[13] = state[13];
   out_8085091648460871539[14] = state[14];
   out_8085091648460871539[15] = state[15];
   out_8085091648460871539[16] = state[16];
   out_8085091648460871539[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3595052572760809885) {
   out_3595052572760809885[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3595052572760809885[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3595052572760809885[2] = 0;
   out_3595052572760809885[3] = 0;
   out_3595052572760809885[4] = 0;
   out_3595052572760809885[5] = 0;
   out_3595052572760809885[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3595052572760809885[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3595052572760809885[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3595052572760809885[9] = 0;
   out_3595052572760809885[10] = 0;
   out_3595052572760809885[11] = 0;
   out_3595052572760809885[12] = 0;
   out_3595052572760809885[13] = 0;
   out_3595052572760809885[14] = 0;
   out_3595052572760809885[15] = 0;
   out_3595052572760809885[16] = 0;
   out_3595052572760809885[17] = 0;
   out_3595052572760809885[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3595052572760809885[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3595052572760809885[20] = 0;
   out_3595052572760809885[21] = 0;
   out_3595052572760809885[22] = 0;
   out_3595052572760809885[23] = 0;
   out_3595052572760809885[24] = 0;
   out_3595052572760809885[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3595052572760809885[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3595052572760809885[27] = 0;
   out_3595052572760809885[28] = 0;
   out_3595052572760809885[29] = 0;
   out_3595052572760809885[30] = 0;
   out_3595052572760809885[31] = 0;
   out_3595052572760809885[32] = 0;
   out_3595052572760809885[33] = 0;
   out_3595052572760809885[34] = 0;
   out_3595052572760809885[35] = 0;
   out_3595052572760809885[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3595052572760809885[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3595052572760809885[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3595052572760809885[39] = 0;
   out_3595052572760809885[40] = 0;
   out_3595052572760809885[41] = 0;
   out_3595052572760809885[42] = 0;
   out_3595052572760809885[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3595052572760809885[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3595052572760809885[45] = 0;
   out_3595052572760809885[46] = 0;
   out_3595052572760809885[47] = 0;
   out_3595052572760809885[48] = 0;
   out_3595052572760809885[49] = 0;
   out_3595052572760809885[50] = 0;
   out_3595052572760809885[51] = 0;
   out_3595052572760809885[52] = 0;
   out_3595052572760809885[53] = 0;
   out_3595052572760809885[54] = 0;
   out_3595052572760809885[55] = 0;
   out_3595052572760809885[56] = 0;
   out_3595052572760809885[57] = 1;
   out_3595052572760809885[58] = 0;
   out_3595052572760809885[59] = 0;
   out_3595052572760809885[60] = 0;
   out_3595052572760809885[61] = 0;
   out_3595052572760809885[62] = 0;
   out_3595052572760809885[63] = 0;
   out_3595052572760809885[64] = 0;
   out_3595052572760809885[65] = 0;
   out_3595052572760809885[66] = dt;
   out_3595052572760809885[67] = 0;
   out_3595052572760809885[68] = 0;
   out_3595052572760809885[69] = 0;
   out_3595052572760809885[70] = 0;
   out_3595052572760809885[71] = 0;
   out_3595052572760809885[72] = 0;
   out_3595052572760809885[73] = 0;
   out_3595052572760809885[74] = 0;
   out_3595052572760809885[75] = 0;
   out_3595052572760809885[76] = 1;
   out_3595052572760809885[77] = 0;
   out_3595052572760809885[78] = 0;
   out_3595052572760809885[79] = 0;
   out_3595052572760809885[80] = 0;
   out_3595052572760809885[81] = 0;
   out_3595052572760809885[82] = 0;
   out_3595052572760809885[83] = 0;
   out_3595052572760809885[84] = 0;
   out_3595052572760809885[85] = dt;
   out_3595052572760809885[86] = 0;
   out_3595052572760809885[87] = 0;
   out_3595052572760809885[88] = 0;
   out_3595052572760809885[89] = 0;
   out_3595052572760809885[90] = 0;
   out_3595052572760809885[91] = 0;
   out_3595052572760809885[92] = 0;
   out_3595052572760809885[93] = 0;
   out_3595052572760809885[94] = 0;
   out_3595052572760809885[95] = 1;
   out_3595052572760809885[96] = 0;
   out_3595052572760809885[97] = 0;
   out_3595052572760809885[98] = 0;
   out_3595052572760809885[99] = 0;
   out_3595052572760809885[100] = 0;
   out_3595052572760809885[101] = 0;
   out_3595052572760809885[102] = 0;
   out_3595052572760809885[103] = 0;
   out_3595052572760809885[104] = dt;
   out_3595052572760809885[105] = 0;
   out_3595052572760809885[106] = 0;
   out_3595052572760809885[107] = 0;
   out_3595052572760809885[108] = 0;
   out_3595052572760809885[109] = 0;
   out_3595052572760809885[110] = 0;
   out_3595052572760809885[111] = 0;
   out_3595052572760809885[112] = 0;
   out_3595052572760809885[113] = 0;
   out_3595052572760809885[114] = 1;
   out_3595052572760809885[115] = 0;
   out_3595052572760809885[116] = 0;
   out_3595052572760809885[117] = 0;
   out_3595052572760809885[118] = 0;
   out_3595052572760809885[119] = 0;
   out_3595052572760809885[120] = 0;
   out_3595052572760809885[121] = 0;
   out_3595052572760809885[122] = 0;
   out_3595052572760809885[123] = 0;
   out_3595052572760809885[124] = 0;
   out_3595052572760809885[125] = 0;
   out_3595052572760809885[126] = 0;
   out_3595052572760809885[127] = 0;
   out_3595052572760809885[128] = 0;
   out_3595052572760809885[129] = 0;
   out_3595052572760809885[130] = 0;
   out_3595052572760809885[131] = 0;
   out_3595052572760809885[132] = 0;
   out_3595052572760809885[133] = 1;
   out_3595052572760809885[134] = 0;
   out_3595052572760809885[135] = 0;
   out_3595052572760809885[136] = 0;
   out_3595052572760809885[137] = 0;
   out_3595052572760809885[138] = 0;
   out_3595052572760809885[139] = 0;
   out_3595052572760809885[140] = 0;
   out_3595052572760809885[141] = 0;
   out_3595052572760809885[142] = 0;
   out_3595052572760809885[143] = 0;
   out_3595052572760809885[144] = 0;
   out_3595052572760809885[145] = 0;
   out_3595052572760809885[146] = 0;
   out_3595052572760809885[147] = 0;
   out_3595052572760809885[148] = 0;
   out_3595052572760809885[149] = 0;
   out_3595052572760809885[150] = 0;
   out_3595052572760809885[151] = 0;
   out_3595052572760809885[152] = 1;
   out_3595052572760809885[153] = 0;
   out_3595052572760809885[154] = 0;
   out_3595052572760809885[155] = 0;
   out_3595052572760809885[156] = 0;
   out_3595052572760809885[157] = 0;
   out_3595052572760809885[158] = 0;
   out_3595052572760809885[159] = 0;
   out_3595052572760809885[160] = 0;
   out_3595052572760809885[161] = 0;
   out_3595052572760809885[162] = 0;
   out_3595052572760809885[163] = 0;
   out_3595052572760809885[164] = 0;
   out_3595052572760809885[165] = 0;
   out_3595052572760809885[166] = 0;
   out_3595052572760809885[167] = 0;
   out_3595052572760809885[168] = 0;
   out_3595052572760809885[169] = 0;
   out_3595052572760809885[170] = 0;
   out_3595052572760809885[171] = 1;
   out_3595052572760809885[172] = 0;
   out_3595052572760809885[173] = 0;
   out_3595052572760809885[174] = 0;
   out_3595052572760809885[175] = 0;
   out_3595052572760809885[176] = 0;
   out_3595052572760809885[177] = 0;
   out_3595052572760809885[178] = 0;
   out_3595052572760809885[179] = 0;
   out_3595052572760809885[180] = 0;
   out_3595052572760809885[181] = 0;
   out_3595052572760809885[182] = 0;
   out_3595052572760809885[183] = 0;
   out_3595052572760809885[184] = 0;
   out_3595052572760809885[185] = 0;
   out_3595052572760809885[186] = 0;
   out_3595052572760809885[187] = 0;
   out_3595052572760809885[188] = 0;
   out_3595052572760809885[189] = 0;
   out_3595052572760809885[190] = 1;
   out_3595052572760809885[191] = 0;
   out_3595052572760809885[192] = 0;
   out_3595052572760809885[193] = 0;
   out_3595052572760809885[194] = 0;
   out_3595052572760809885[195] = 0;
   out_3595052572760809885[196] = 0;
   out_3595052572760809885[197] = 0;
   out_3595052572760809885[198] = 0;
   out_3595052572760809885[199] = 0;
   out_3595052572760809885[200] = 0;
   out_3595052572760809885[201] = 0;
   out_3595052572760809885[202] = 0;
   out_3595052572760809885[203] = 0;
   out_3595052572760809885[204] = 0;
   out_3595052572760809885[205] = 0;
   out_3595052572760809885[206] = 0;
   out_3595052572760809885[207] = 0;
   out_3595052572760809885[208] = 0;
   out_3595052572760809885[209] = 1;
   out_3595052572760809885[210] = 0;
   out_3595052572760809885[211] = 0;
   out_3595052572760809885[212] = 0;
   out_3595052572760809885[213] = 0;
   out_3595052572760809885[214] = 0;
   out_3595052572760809885[215] = 0;
   out_3595052572760809885[216] = 0;
   out_3595052572760809885[217] = 0;
   out_3595052572760809885[218] = 0;
   out_3595052572760809885[219] = 0;
   out_3595052572760809885[220] = 0;
   out_3595052572760809885[221] = 0;
   out_3595052572760809885[222] = 0;
   out_3595052572760809885[223] = 0;
   out_3595052572760809885[224] = 0;
   out_3595052572760809885[225] = 0;
   out_3595052572760809885[226] = 0;
   out_3595052572760809885[227] = 0;
   out_3595052572760809885[228] = 1;
   out_3595052572760809885[229] = 0;
   out_3595052572760809885[230] = 0;
   out_3595052572760809885[231] = 0;
   out_3595052572760809885[232] = 0;
   out_3595052572760809885[233] = 0;
   out_3595052572760809885[234] = 0;
   out_3595052572760809885[235] = 0;
   out_3595052572760809885[236] = 0;
   out_3595052572760809885[237] = 0;
   out_3595052572760809885[238] = 0;
   out_3595052572760809885[239] = 0;
   out_3595052572760809885[240] = 0;
   out_3595052572760809885[241] = 0;
   out_3595052572760809885[242] = 0;
   out_3595052572760809885[243] = 0;
   out_3595052572760809885[244] = 0;
   out_3595052572760809885[245] = 0;
   out_3595052572760809885[246] = 0;
   out_3595052572760809885[247] = 1;
   out_3595052572760809885[248] = 0;
   out_3595052572760809885[249] = 0;
   out_3595052572760809885[250] = 0;
   out_3595052572760809885[251] = 0;
   out_3595052572760809885[252] = 0;
   out_3595052572760809885[253] = 0;
   out_3595052572760809885[254] = 0;
   out_3595052572760809885[255] = 0;
   out_3595052572760809885[256] = 0;
   out_3595052572760809885[257] = 0;
   out_3595052572760809885[258] = 0;
   out_3595052572760809885[259] = 0;
   out_3595052572760809885[260] = 0;
   out_3595052572760809885[261] = 0;
   out_3595052572760809885[262] = 0;
   out_3595052572760809885[263] = 0;
   out_3595052572760809885[264] = 0;
   out_3595052572760809885[265] = 0;
   out_3595052572760809885[266] = 1;
   out_3595052572760809885[267] = 0;
   out_3595052572760809885[268] = 0;
   out_3595052572760809885[269] = 0;
   out_3595052572760809885[270] = 0;
   out_3595052572760809885[271] = 0;
   out_3595052572760809885[272] = 0;
   out_3595052572760809885[273] = 0;
   out_3595052572760809885[274] = 0;
   out_3595052572760809885[275] = 0;
   out_3595052572760809885[276] = 0;
   out_3595052572760809885[277] = 0;
   out_3595052572760809885[278] = 0;
   out_3595052572760809885[279] = 0;
   out_3595052572760809885[280] = 0;
   out_3595052572760809885[281] = 0;
   out_3595052572760809885[282] = 0;
   out_3595052572760809885[283] = 0;
   out_3595052572760809885[284] = 0;
   out_3595052572760809885[285] = 1;
   out_3595052572760809885[286] = 0;
   out_3595052572760809885[287] = 0;
   out_3595052572760809885[288] = 0;
   out_3595052572760809885[289] = 0;
   out_3595052572760809885[290] = 0;
   out_3595052572760809885[291] = 0;
   out_3595052572760809885[292] = 0;
   out_3595052572760809885[293] = 0;
   out_3595052572760809885[294] = 0;
   out_3595052572760809885[295] = 0;
   out_3595052572760809885[296] = 0;
   out_3595052572760809885[297] = 0;
   out_3595052572760809885[298] = 0;
   out_3595052572760809885[299] = 0;
   out_3595052572760809885[300] = 0;
   out_3595052572760809885[301] = 0;
   out_3595052572760809885[302] = 0;
   out_3595052572760809885[303] = 0;
   out_3595052572760809885[304] = 1;
   out_3595052572760809885[305] = 0;
   out_3595052572760809885[306] = 0;
   out_3595052572760809885[307] = 0;
   out_3595052572760809885[308] = 0;
   out_3595052572760809885[309] = 0;
   out_3595052572760809885[310] = 0;
   out_3595052572760809885[311] = 0;
   out_3595052572760809885[312] = 0;
   out_3595052572760809885[313] = 0;
   out_3595052572760809885[314] = 0;
   out_3595052572760809885[315] = 0;
   out_3595052572760809885[316] = 0;
   out_3595052572760809885[317] = 0;
   out_3595052572760809885[318] = 0;
   out_3595052572760809885[319] = 0;
   out_3595052572760809885[320] = 0;
   out_3595052572760809885[321] = 0;
   out_3595052572760809885[322] = 0;
   out_3595052572760809885[323] = 1;
}
void h_4(double *state, double *unused, double *out_1930858472369212798) {
   out_1930858472369212798[0] = state[6] + state[9];
   out_1930858472369212798[1] = state[7] + state[10];
   out_1930858472369212798[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8946165505109091357) {
   out_8946165505109091357[0] = 0;
   out_8946165505109091357[1] = 0;
   out_8946165505109091357[2] = 0;
   out_8946165505109091357[3] = 0;
   out_8946165505109091357[4] = 0;
   out_8946165505109091357[5] = 0;
   out_8946165505109091357[6] = 1;
   out_8946165505109091357[7] = 0;
   out_8946165505109091357[8] = 0;
   out_8946165505109091357[9] = 1;
   out_8946165505109091357[10] = 0;
   out_8946165505109091357[11] = 0;
   out_8946165505109091357[12] = 0;
   out_8946165505109091357[13] = 0;
   out_8946165505109091357[14] = 0;
   out_8946165505109091357[15] = 0;
   out_8946165505109091357[16] = 0;
   out_8946165505109091357[17] = 0;
   out_8946165505109091357[18] = 0;
   out_8946165505109091357[19] = 0;
   out_8946165505109091357[20] = 0;
   out_8946165505109091357[21] = 0;
   out_8946165505109091357[22] = 0;
   out_8946165505109091357[23] = 0;
   out_8946165505109091357[24] = 0;
   out_8946165505109091357[25] = 1;
   out_8946165505109091357[26] = 0;
   out_8946165505109091357[27] = 0;
   out_8946165505109091357[28] = 1;
   out_8946165505109091357[29] = 0;
   out_8946165505109091357[30] = 0;
   out_8946165505109091357[31] = 0;
   out_8946165505109091357[32] = 0;
   out_8946165505109091357[33] = 0;
   out_8946165505109091357[34] = 0;
   out_8946165505109091357[35] = 0;
   out_8946165505109091357[36] = 0;
   out_8946165505109091357[37] = 0;
   out_8946165505109091357[38] = 0;
   out_8946165505109091357[39] = 0;
   out_8946165505109091357[40] = 0;
   out_8946165505109091357[41] = 0;
   out_8946165505109091357[42] = 0;
   out_8946165505109091357[43] = 0;
   out_8946165505109091357[44] = 1;
   out_8946165505109091357[45] = 0;
   out_8946165505109091357[46] = 0;
   out_8946165505109091357[47] = 1;
   out_8946165505109091357[48] = 0;
   out_8946165505109091357[49] = 0;
   out_8946165505109091357[50] = 0;
   out_8946165505109091357[51] = 0;
   out_8946165505109091357[52] = 0;
   out_8946165505109091357[53] = 0;
}
void h_10(double *state, double *unused, double *out_8243571029602534059) {
   out_8243571029602534059[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8243571029602534059[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8243571029602534059[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6374356987050722121) {
   out_6374356987050722121[0] = 0;
   out_6374356987050722121[1] = 9.8100000000000005*cos(state[1]);
   out_6374356987050722121[2] = 0;
   out_6374356987050722121[3] = 0;
   out_6374356987050722121[4] = -state[8];
   out_6374356987050722121[5] = state[7];
   out_6374356987050722121[6] = 0;
   out_6374356987050722121[7] = state[5];
   out_6374356987050722121[8] = -state[4];
   out_6374356987050722121[9] = 0;
   out_6374356987050722121[10] = 0;
   out_6374356987050722121[11] = 0;
   out_6374356987050722121[12] = 1;
   out_6374356987050722121[13] = 0;
   out_6374356987050722121[14] = 0;
   out_6374356987050722121[15] = 1;
   out_6374356987050722121[16] = 0;
   out_6374356987050722121[17] = 0;
   out_6374356987050722121[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6374356987050722121[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6374356987050722121[20] = 0;
   out_6374356987050722121[21] = state[8];
   out_6374356987050722121[22] = 0;
   out_6374356987050722121[23] = -state[6];
   out_6374356987050722121[24] = -state[5];
   out_6374356987050722121[25] = 0;
   out_6374356987050722121[26] = state[3];
   out_6374356987050722121[27] = 0;
   out_6374356987050722121[28] = 0;
   out_6374356987050722121[29] = 0;
   out_6374356987050722121[30] = 0;
   out_6374356987050722121[31] = 1;
   out_6374356987050722121[32] = 0;
   out_6374356987050722121[33] = 0;
   out_6374356987050722121[34] = 1;
   out_6374356987050722121[35] = 0;
   out_6374356987050722121[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6374356987050722121[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6374356987050722121[38] = 0;
   out_6374356987050722121[39] = -state[7];
   out_6374356987050722121[40] = state[6];
   out_6374356987050722121[41] = 0;
   out_6374356987050722121[42] = state[4];
   out_6374356987050722121[43] = -state[3];
   out_6374356987050722121[44] = 0;
   out_6374356987050722121[45] = 0;
   out_6374356987050722121[46] = 0;
   out_6374356987050722121[47] = 0;
   out_6374356987050722121[48] = 0;
   out_6374356987050722121[49] = 0;
   out_6374356987050722121[50] = 1;
   out_6374356987050722121[51] = 0;
   out_6374356987050722121[52] = 0;
   out_6374356987050722121[53] = 1;
}
void h_13(double *state, double *unused, double *out_5808400492251389865) {
   out_5808400492251389865[0] = state[3];
   out_5808400492251389865[1] = state[4];
   out_5808400492251389865[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6288304743268127458) {
   out_6288304743268127458[0] = 0;
   out_6288304743268127458[1] = 0;
   out_6288304743268127458[2] = 0;
   out_6288304743268127458[3] = 1;
   out_6288304743268127458[4] = 0;
   out_6288304743268127458[5] = 0;
   out_6288304743268127458[6] = 0;
   out_6288304743268127458[7] = 0;
   out_6288304743268127458[8] = 0;
   out_6288304743268127458[9] = 0;
   out_6288304743268127458[10] = 0;
   out_6288304743268127458[11] = 0;
   out_6288304743268127458[12] = 0;
   out_6288304743268127458[13] = 0;
   out_6288304743268127458[14] = 0;
   out_6288304743268127458[15] = 0;
   out_6288304743268127458[16] = 0;
   out_6288304743268127458[17] = 0;
   out_6288304743268127458[18] = 0;
   out_6288304743268127458[19] = 0;
   out_6288304743268127458[20] = 0;
   out_6288304743268127458[21] = 0;
   out_6288304743268127458[22] = 1;
   out_6288304743268127458[23] = 0;
   out_6288304743268127458[24] = 0;
   out_6288304743268127458[25] = 0;
   out_6288304743268127458[26] = 0;
   out_6288304743268127458[27] = 0;
   out_6288304743268127458[28] = 0;
   out_6288304743268127458[29] = 0;
   out_6288304743268127458[30] = 0;
   out_6288304743268127458[31] = 0;
   out_6288304743268127458[32] = 0;
   out_6288304743268127458[33] = 0;
   out_6288304743268127458[34] = 0;
   out_6288304743268127458[35] = 0;
   out_6288304743268127458[36] = 0;
   out_6288304743268127458[37] = 0;
   out_6288304743268127458[38] = 0;
   out_6288304743268127458[39] = 0;
   out_6288304743268127458[40] = 0;
   out_6288304743268127458[41] = 1;
   out_6288304743268127458[42] = 0;
   out_6288304743268127458[43] = 0;
   out_6288304743268127458[44] = 0;
   out_6288304743268127458[45] = 0;
   out_6288304743268127458[46] = 0;
   out_6288304743268127458[47] = 0;
   out_6288304743268127458[48] = 0;
   out_6288304743268127458[49] = 0;
   out_6288304743268127458[50] = 0;
   out_6288304743268127458[51] = 0;
   out_6288304743268127458[52] = 0;
   out_6288304743268127458[53] = 0;
}
void h_14(double *state, double *unused, double *out_3334762136198443568) {
   out_3334762136198443568[0] = state[6];
   out_3334762136198443568[1] = state[7];
   out_3334762136198443568[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5863377072813719061) {
   out_5863377072813719061[0] = 0;
   out_5863377072813719061[1] = 0;
   out_5863377072813719061[2] = 0;
   out_5863377072813719061[3] = 0;
   out_5863377072813719061[4] = 0;
   out_5863377072813719061[5] = 0;
   out_5863377072813719061[6] = 1;
   out_5863377072813719061[7] = 0;
   out_5863377072813719061[8] = 0;
   out_5863377072813719061[9] = 0;
   out_5863377072813719061[10] = 0;
   out_5863377072813719061[11] = 0;
   out_5863377072813719061[12] = 0;
   out_5863377072813719061[13] = 0;
   out_5863377072813719061[14] = 0;
   out_5863377072813719061[15] = 0;
   out_5863377072813719061[16] = 0;
   out_5863377072813719061[17] = 0;
   out_5863377072813719061[18] = 0;
   out_5863377072813719061[19] = 0;
   out_5863377072813719061[20] = 0;
   out_5863377072813719061[21] = 0;
   out_5863377072813719061[22] = 0;
   out_5863377072813719061[23] = 0;
   out_5863377072813719061[24] = 0;
   out_5863377072813719061[25] = 1;
   out_5863377072813719061[26] = 0;
   out_5863377072813719061[27] = 0;
   out_5863377072813719061[28] = 0;
   out_5863377072813719061[29] = 0;
   out_5863377072813719061[30] = 0;
   out_5863377072813719061[31] = 0;
   out_5863377072813719061[32] = 0;
   out_5863377072813719061[33] = 0;
   out_5863377072813719061[34] = 0;
   out_5863377072813719061[35] = 0;
   out_5863377072813719061[36] = 0;
   out_5863377072813719061[37] = 0;
   out_5863377072813719061[38] = 0;
   out_5863377072813719061[39] = 0;
   out_5863377072813719061[40] = 0;
   out_5863377072813719061[41] = 0;
   out_5863377072813719061[42] = 0;
   out_5863377072813719061[43] = 0;
   out_5863377072813719061[44] = 1;
   out_5863377072813719061[45] = 0;
   out_5863377072813719061[46] = 0;
   out_5863377072813719061[47] = 0;
   out_5863377072813719061[48] = 0;
   out_5863377072813719061[49] = 0;
   out_5863377072813719061[50] = 0;
   out_5863377072813719061[51] = 0;
   out_5863377072813719061[52] = 0;
   out_5863377072813719061[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_4071983497605841298) {
  err_fun(nom_x, delta_x, out_4071983497605841298);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6377140991684214688) {
  inv_err_fun(nom_x, true_x, out_6377140991684214688);
}
void pose_H_mod_fun(double *state, double *out_7748218023226193253) {
  H_mod_fun(state, out_7748218023226193253);
}
void pose_f_fun(double *state, double dt, double *out_8085091648460871539) {
  f_fun(state,  dt, out_8085091648460871539);
}
void pose_F_fun(double *state, double dt, double *out_3595052572760809885) {
  F_fun(state,  dt, out_3595052572760809885);
}
void pose_h_4(double *state, double *unused, double *out_1930858472369212798) {
  h_4(state, unused, out_1930858472369212798);
}
void pose_H_4(double *state, double *unused, double *out_8946165505109091357) {
  H_4(state, unused, out_8946165505109091357);
}
void pose_h_10(double *state, double *unused, double *out_8243571029602534059) {
  h_10(state, unused, out_8243571029602534059);
}
void pose_H_10(double *state, double *unused, double *out_6374356987050722121) {
  H_10(state, unused, out_6374356987050722121);
}
void pose_h_13(double *state, double *unused, double *out_5808400492251389865) {
  h_13(state, unused, out_5808400492251389865);
}
void pose_H_13(double *state, double *unused, double *out_6288304743268127458) {
  H_13(state, unused, out_6288304743268127458);
}
void pose_h_14(double *state, double *unused, double *out_3334762136198443568) {
  h_14(state, unused, out_3334762136198443568);
}
void pose_H_14(double *state, double *unused, double *out_5863377072813719061) {
  H_14(state, unused, out_5863377072813719061);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
