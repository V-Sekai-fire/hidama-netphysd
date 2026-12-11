#include "slang-cpp-prelude.h"

#ifdef SLANG_PRELUDE_NAMESPACE
using namespace SLANG_PRELUDE_NAMESPACE;
#endif

#line 1568 "../runtime/kanren_search.slang"
struct GlobalParams_0 {
	RWStructuredBuffer<int32_t> W_0;
	RWStructuredBuffer<int32_t> H_0;
	RWStructuredBuffer<int32_t> R_0;
	RWStructuredBuffer<int32_t> S_0;
	RWStructuredBuffer<int32_t> C_0;
	RWStructuredBuffer<int32_t> EV_0;
	RWStructuredBuffer<int32_t> K_0;
	RWStructuredBuffer<int32_t> KV_0;
	RWStructuredBuffer<int32_t> MP_0;
	RWStructuredBuffer<int32_t> OC_0;
	RWStructuredBuffer<int32_t> B_0;
	RWStructuredBuffer<int32_t> RS_0;
	RWStructuredBuffer<int32_t> CP_0;
	RWStructuredBuffer<int32_t> TR_0;
};

#line 1568
struct KernelContext_0 {
	GlobalParams_0 *globalParams_0;
};

#line 30
static void die_0(int32_t code_0, KernelContext_0 *kernelContext_0) {
#line 31
	if ((*(&(kernelContext_0->globalParams_0->R_0)[int(1)])) == int(0)) {
#line 32
		*(&(kernelContext_0->globalParams_0->R_0)[int(1)]) = code_0;

#line 31
	}

	return;
}

#line 36
static int32_t alloc_0(int32_t n_0, KernelContext_0 *kernelContext_1) {
#line 37
	int32_t *_S1 = (&(kernelContext_1->globalParams_0->R_0)[int(0)]);

#line 37
	int32_t t_0 = *_S1;
	int32_t _S2 = *_S1 + n_0;

#line 38
	if (_S2 > (*(&(kernelContext_1->globalParams_0->R_0)[int(15)]))) {
#line 38
		die_0(int(1), kernelContext_1);

		return int(64);
	}
	*(&(kernelContext_1->globalParams_0->R_0)[int(0)]) = _S2;
	return t_0;
}

static int32_t mk_0(int32_t tag_0, KernelContext_0 *kernelContext_2) {
#line 46
	int32_t _S3 = alloc_0(int(4), kernelContext_2);

	*(&(kernelContext_2->globalParams_0->H_0)[_S3]) = tag_0;
	*(&(kernelContext_2->globalParams_0->H_0)[_S3 + int(1)]) = int(0);
	return _S3;
}

#line 247
static int32_t konst_new_0(int32_t i_0, KernelContext_0 *kernelContext_3) {
#line 248
	int32_t k_0 = int(5) + int(3) * *(&(kernelContext_3->globalParams_0->W_0)[int(1)]) + int(3) * i_0;
	int32_t *_S4 = (&(kernelContext_3->globalParams_0->W_0)[k_0]);

#line 249
	int32_t kind_0 = *_S4;

#line 249
	int32_t t_1;

	if ((*_S4) == int(1)) {
#line 251
		int32_t _S5 = mk_0(int(2), kernelContext_3);

		*(&(kernelContext_3->globalParams_0->H_0)[_S5 + int(2)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(1)]);
		*(&(kernelContext_3->globalParams_0->H_0)[_S5 + int(3)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(2)]);

#line 254
		t_1 = _S5;

#line 251
	} else {
		if (kind_0 == int(2)) {
#line 256
			int32_t _S6 = mk_0(int(3), kernelContext_3);

			*(&(kernelContext_3->globalParams_0->H_0)[_S6 + int(2)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(1)]);
			*(&(kernelContext_3->globalParams_0->H_0)[_S6 + int(3)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(2)]);

#line 259
			t_1 = _S6;

#line 256
		} else {
			if (kind_0 == int(3)) {
#line 261
				int32_t _S7 = mk_0(int(4), kernelContext_3);

				int32_t *_S8 = (&(kernelContext_3->globalParams_0->H_0)[_S7 + int(1)]);

#line 263
				if ((*(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(1)])) != int(0)) {
#line 263
					t_1 = int(1);

#line 263
				} else {
#line 263
					t_1 = int(0);

#line 263
				}

#line 263
				*_S8 = t_1;

#line 263
				t_1 = _S7;

#line 261
			} else {
#line 261
				int32_t _S9 = mk_0(int(5), kernelContext_3);

#line 266
				*(&(kernelContext_3->globalParams_0->H_0)[_S9 + int(1)]) = *(&(kernelContext_3->globalParams_0->W_0)[k_0 + int(1)]);

#line 266
				t_1 = _S9;

#line 261
			}

#line 256
		}

#line 251
	}

#line 270
	return t_1;
}

#line 74
static void reroot_0(int32_t v0_0, KernelContext_0 *kernelContext_4) {
#line 74
	bool _S10;
	if ((*(&(kernelContext_4->globalParams_0->H_0)[v0_0])) == int(1)) {
#line 76
		return;
	}

#line 76
	int32_t x_0 = v0_0;

#line 76
	int32_t sp_0 = int(0);

	for (;;) {
#line 80
		if ((*(&(kernelContext_4->globalParams_0->H_0)[x_0])) == int(2)) {
#line 80
			_S10 = (*(&(kernelContext_4->globalParams_0->R_0)[int(1)])) == int(0);

#line 80
		} else {
#line 80
			_S10 = false;

#line 80
		}

#line 80
		if (_S10) {
		} else {
#line 80
			break;
		}

#line 81
		if (sp_0 > (*(&(kernelContext_4->globalParams_0->R_0)[int(23)]) - int(1))) {
#line 81
			die_0(int(1), kernelContext_4);

			return;
		}
		*(&(kernelContext_4->globalParams_0->RS_0)[sp_0]) = x_0;
		int32_t _S11 = sp_0 + int(1);

#line 86
		x_0 = *(&(kernelContext_4->globalParams_0->H_0)[x_0 + int(3)]);

#line 86
		sp_0 = _S11;

#line 80
	}

#line 89
	for (;;) {
#line 89
		if (sp_0 > int(0)) {
#line 89
			_S10 = (*(&(kernelContext_4->globalParams_0->R_0)[int(1)])) == int(0);

#line 89
		} else {
#line 89
			_S10 = false;

#line 89
		}

#line 89
		if (_S10) {
		} else {
#line 89
			break;
		}

#line 90
		int32_t sp_1 = sp_0 - int(1);
		int32_t *_S12 = (&(kernelContext_4->globalParams_0->RS_0)[sp_1]);

#line 91
		int32_t d_0 = *_S12;
		int32_t r_0 = *(&(kernelContext_4->globalParams_0->H_0)[*_S12 + int(3)]);
		int32_t *_S13 = (&(kernelContext_4->globalParams_0->H_0)[*_S12 + int(1)]);

#line 93
		int32_t i_1 = *_S13;
		int32_t old_0 = *(&(kernelContext_4->globalParams_0->B_0)[*_S13]);
		*(&(kernelContext_4->globalParams_0->B_0)[*_S13]) = *(&(kernelContext_4->globalParams_0->H_0)[*_S12 + int(2)]);
		*(&(kernelContext_4->globalParams_0->H_0)[r_0]) = int(2);
		*(&(kernelContext_4->globalParams_0->H_0)[r_0 + int(1)]) = i_1;
		*(&(kernelContext_4->globalParams_0->H_0)[r_0 + int(2)]) = old_0;
		*(&(kernelContext_4->globalParams_0->H_0)[r_0 + int(3)]) = d_0;
		*(&(kernelContext_4->globalParams_0->H_0)[d_0]) = int(1);

#line 100
		sp_0 = sp_1;

#line 89
	}

#line 102
	return;
}

#line 1387
static int32_t push_0(int32_t pc_0, int32_t next_0, KernelContext_0 *kernelContext_5) {
#line 1387
	int32_t _S14 = alloc_0(int(2), kernelContext_5);

	*(&(kernelContext_5->globalParams_0->H_0)[_S14]) = pc_0;
	*(&(kernelContext_5->globalParams_0->H_0)[_S14 + int(1)]) = next_0;
	return _S14;
}

#line 273
static int32_t konst_0(int32_t i_2, KernelContext_0 *kernelContext_6) {
#line 274
	return *(&(kernelContext_6->globalParams_0->H_0)[*(&(kernelContext_6->globalParams_0->R_0)[int(34)]) + i_2]);
}

static int32_t inst_0(int32_t *pc_1, int32_t frame_0, KernelContext_0 *kernelContext_7) {
	*(&(kernelContext_7->globalParams_0->S_0)[int(0)]) = int(8);

#line 279
	int32_t sp_2 = int(1);
	for (;;) {
#line 280
		bool _S15;

#line 280
		if (sp_2 > int(0)) {
#line 280
			_S15 = (*(&(kernelContext_7->globalParams_0->R_0)[int(1)])) == int(0);

#line 280
		} else {
#line 280
			_S15 = false;

#line 280
		}

#line 280
		if (_S15) {
		} else {
#line 280
			break;
		}

#line 281
		int32_t sp_3 = sp_2 - int(1);
		int32_t hole_0 = *(&(kernelContext_7->globalParams_0->S_0)[sp_3]);
		int32_t k_1 = *(&(kernelContext_7->globalParams_0->W_0)[*pc_1]);
		*pc_1 = *pc_1 + int(1);

#line 284
		int32_t t_2;

#line 284
		int32_t sp_4;

		if (k_1 == int(1)) {
#line 287
			int32_t _S16 = *(&(kernelContext_7->globalParams_0->H_0)[frame_0 + *(&(kernelContext_7->globalParams_0->W_0)[*pc_1])]);
			*pc_1 = *pc_1 + int(1);

#line 288
			t_2 = _S16;

#line 288
			sp_4 = sp_3;

#line 286
		} else {
			if (k_1 == int(2)) {
#line 290
				int32_t _S17 = konst_0(*(&(kernelContext_7->globalParams_0->W_0)[*pc_1]), kernelContext_7);

				*pc_1 = *pc_1 + int(1);

#line 292
				t_2 = _S17;

#line 292
				sp_4 = sp_3;

#line 290
			} else {
				if (k_1 == int(4)) {
#line 294
					t_2 = int(16);

#line 294
					sp_4 = sp_3;

#line 294
				} else {
					int32_t _S18 = sp_3 + int(2);

#line 297
					if (_S18 > (*(&(kernelContext_7->globalParams_0->R_0)[int(16)]))) {
#line 297
						die_0(int(1), kernelContext_7);

						return int(16);
					}

#line 299
					int32_t _S19 = mk_0(int(7), kernelContext_7);

					*(&(kernelContext_7->globalParams_0->S_0)[sp_3]) = _S19 + int(3);
					*(&(kernelContext_7->globalParams_0->S_0)[sp_3 + int(1)]) = _S19 + int(2);

#line 303
					t_2 = _S19;

#line 303
					sp_4 = _S18;

#line 294
				}

#line 290
			}

#line 286
		}

#line 308
		*(&(kernelContext_7->globalParams_0->H_0)[hole_0]) = t_2;

#line 308
		sp_2 = sp_4;

#line 280
	}

#line 310
	return *(&(kernelContext_7->globalParams_0->H_0)[int(8)]);
}

#line 104
static int32_t walk_0(int32_t t0_0, int32_t s_0, KernelContext_0 *kernelContext_8) {
#line 105
	if (s_0 != int(0)) {
#line 105
		reroot_0(s_0, kernelContext_8);

#line 105
	}

#line 105
	int32_t t_3 = t0_0;

	for (;;) {
#line 109
		bool _S20;

#line 109
		if ((*(&(kernelContext_8->globalParams_0->H_0)[t_3])) == int(1)) {
#line 109
			_S20 = (*(&(kernelContext_8->globalParams_0->R_0)[int(1)])) == int(0);

#line 109
		} else {
#line 109
			_S20 = false;

#line 109
		}

#line 109
		if (_S20) {
		} else {
#line 109
			break;
		}

#line 109
		bool _S21;
		if (s_0 == int(0)) {
#line 110
			_S21 = (*(&(kernelContext_8->globalParams_0->R_0)[int(24)])) == int(0);

#line 110
		} else {
#line 110
			_S21 = false;

#line 110
		}

#line 110
		if (_S21) {
#line 111
			return t_3;
		}
		int32_t *_S22 = (&(kernelContext_8->globalParams_0->H_0)[t_3 + int(1)]);

#line 113
		int32_t id_0 = *_S22;

#line 113
		bool _S23;
		if ((*_S22) < int(0)) {
#line 114
			_S23 = true;

#line 114
		} else {
#line 114
			_S23 = id_0 > (*(&(kernelContext_8->globalParams_0->R_0)[int(22)]) - int(1));

#line 114
		}

#line 114
		if (_S23) {
#line 115
			return t_3;
		}
		int32_t *_S24 = (&(kernelContext_8->globalParams_0->B_0)[id_0]);

#line 117
		int32_t b_0 = *_S24;
		if ((*_S24) == int(0)) {
#line 119
			return t_3;
		}

#line 119
		t_3 = b_0;

#line 109
	}

#line 123
	return t_3;
}

#line 156
static int32_t occurs_0(int32_t vid_0, int32_t t0_1, int32_t s_1, KernelContext_0 *kernelContext_9) {
	*(&(kernelContext_9->globalParams_0->OC_0)[int(0)]) = t0_1;

#line 158
	int32_t sp_5 = int(1);
	for (;;) {
#line 159
		bool _S25;

#line 159
		if (sp_5 > int(0)) {
#line 159
			_S25 = (*(&(kernelContext_9->globalParams_0->R_0)[int(1)])) == int(0);

#line 159
		} else {
#line 159
			_S25 = false;

#line 159
		}

#line 159
		if (_S25) {
		} else {
#line 159
			break;
		}

#line 160
		int32_t sp_6 = sp_5 - int(1);

#line 160
		int32_t _S26 = walk_0(*(&(kernelContext_9->globalParams_0->OC_0)[sp_6]), s_1, kernelContext_9);

		if ((*(&(kernelContext_9->globalParams_0->H_0)[_S26])) == int(1)) {
#line 163
			if ((*(&(kernelContext_9->globalParams_0->H_0)[_S26 + int(1)])) == vid_0) {
#line 164
				return int(1);
			}

#line 164
			sp_5 = sp_6;

#line 162
		} else {
#line 162
			int32_t sp_7;

#line 167
			if ((*(&(kernelContext_9->globalParams_0->H_0)[_S26])) == int(7)) {
#line 168
				int32_t _S27 = sp_6 + int(2);

#line 168
				if (_S27 > (*(&(kernelContext_9->globalParams_0->R_0)[int(21)]))) {
#line 168
					die_0(int(1), kernelContext_9);

					return int(1);
				}
				*(&(kernelContext_9->globalParams_0->OC_0)[sp_6]) = *(&(kernelContext_9->globalParams_0->H_0)[_S26 + int(3)]);
				*(&(kernelContext_9->globalParams_0->OC_0)[sp_6 + int(1)]) = *(&(kernelContext_9->globalParams_0->H_0)[_S26 + int(2)]);

#line 173
				sp_7 = _S27;

#line 167
			} else {
#line 167
				sp_7 = sp_6;

#line 167
			}

#line 167
			sp_5 = sp_7;

#line 162
		}

#line 159
	}

#line 178
	return int(0);
}

#line 126
static int32_t ext_0(int32_t s_2, int32_t x_1, int32_t t_4, KernelContext_0 *kernelContext_10) {
#line 126
	bool _S28;
	if (x_1 < int(0)) {
#line 127
		_S28 = true;

#line 127
	} else {
#line 127
		_S28 = x_1 > (*(&(kernelContext_10->globalParams_0->R_0)[int(22)]) - int(1));

#line 127
	}

#line 127
	if (_S28) {
#line 127
		die_0(int(1), kernelContext_10);

		return s_2;
	}
	if ((*(&(kernelContext_10->globalParams_0->R_0)[int(24)])) == int(1)) {
#line 132
		if ((*(&(kernelContext_10->globalParams_0->R_0)[int(29)])) > (*(&(kernelContext_10->globalParams_0->R_0)[int(33)]) - int(1))) {
#line 132
			die_0(int(1), kernelContext_10);

			return s_2;
		}
		*(&(kernelContext_10->globalParams_0->B_0)[x_1]) = t_4;
		*(&(kernelContext_10->globalParams_0->TR_0)[*(&(kernelContext_10->globalParams_0->R_0)[int(29)])]) = x_1;
		*(&(kernelContext_10->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_10->globalParams_0->R_0)[int(29)]) + int(1);
		return s_2;
	}

#line 139
	reroot_0(s_2, kernelContext_10);

#line 139
	int32_t _S29 = alloc_0(int(4), kernelContext_10);

	*(&(kernelContext_10->globalParams_0->H_0)[_S29]) = int(1);
	*(&(kernelContext_10->globalParams_0->H_0)[_S29 + int(1)]) = int(0);
	*(&(kernelContext_10->globalParams_0->H_0)[_S29 + int(2)]) = int(0);
	*(&(kernelContext_10->globalParams_0->H_0)[_S29 + int(3)]) = int(0);
	int32_t old_1 = *(&(kernelContext_10->globalParams_0->B_0)[x_1]);
	*(&(kernelContext_10->globalParams_0->B_0)[x_1]) = t_4;
	*(&(kernelContext_10->globalParams_0->H_0)[s_2]) = int(2);
	*(&(kernelContext_10->globalParams_0->H_0)[s_2 + int(1)]) = x_1;
	*(&(kernelContext_10->globalParams_0->H_0)[s_2 + int(2)]) = old_1;
	*(&(kernelContext_10->globalParams_0->H_0)[s_2 + int(3)]) = _S29;
	return _S29;
}

#line 181
static int32_t unify_0(int32_t u0_0, int32_t v0_1, int32_t *s_3, KernelContext_0 *kernelContext_11) {
	*(&(kernelContext_11->globalParams_0->S_0)[int(0)]) = u0_0;
	*(&(kernelContext_11->globalParams_0->S_0)[int(1)]) = v0_1;

#line 184
	int32_t sp_8 = int(1);
	for (;;) {
#line 185
		bool _S30;

#line 185
		if (sp_8 > int(0)) {
#line 185
			_S30 = (*(&(kernelContext_11->globalParams_0->R_0)[int(1)])) == int(0);

#line 185
		} else {
#line 185
			_S30 = false;

#line 185
		}

#line 185
		if (_S30) {
		} else {
#line 185
			break;
		}

#line 186
		int32_t sp_9 = sp_8 - int(1);
		int32_t _S31 = int(2) * sp_9;

#line 187
		int32_t _S32 = walk_0(*(&(kernelContext_11->globalParams_0->S_0)[_S31]), *s_3, kernelContext_11);
		int32_t _S33 = _S31 + int(1);

#line 188
		int32_t _S34 = walk_0(*(&(kernelContext_11->globalParams_0->S_0)[_S33]), *s_3, kernelContext_11);
		int32_t *_S35 = (&(kernelContext_11->globalParams_0->H_0)[_S32]);

#line 189
		int32_t tu_0 = *_S35;
		int32_t tw_0 = *(&(kernelContext_11->globalParams_0->H_0)[_S34]);
		bool _S36 = (*_S35) == int(1);

#line 191
		bool _S37;

#line 191
		if (_S36) {
#line 191
			_S37 = tw_0 == int(1);

#line 191
		} else {
#line 191
			_S37 = false;

#line 191
		}

#line 191
		bool _S38;

#line 191
		if (_S37) {
#line 191
			_S38 = (*(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(1)])) == (*(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(1)]));

#line 191
		} else {
#line 191
			_S38 = false;

#line 191
		}

#line 191
		int32_t sp_10;

#line 191
		if (_S38) {
#line 191
			sp_10 = sp_9;

#line 191
		} else {
#line 191
			bool _S39;

			if (_S36) {
#line 195
				if (tw_0 == int(7)) {
#line 195
					int32_t _S40 = occurs_0(*(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(1)]), _S34, *s_3, kernelContext_11);

#line 195
					_S39 = _S40 == int(1);

#line 195
				} else {
#line 195
					_S39 = false;

#line 195
				}

#line 195
				if (_S39) {
#line 196
					return int(0);
				}

#line 196
				int32_t _S41 = ext_0(*s_3, *(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(1)]), _S34, kernelContext_11);

				*s_3 = _S41;

#line 198
				sp_10 = sp_9;

#line 194
			} else {
				if (tw_0 == int(1)) {
#line 201
					if (tu_0 == int(7)) {
#line 201
						int32_t _S42 = occurs_0(*(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(1)]), _S32, *s_3, kernelContext_11);

#line 201
						_S39 = _S42 == int(1);

#line 201
					} else {
#line 201
						_S39 = false;

#line 201
					}

#line 201
					if (_S39) {
#line 202
						return int(0);
					}

#line 202
					int32_t _S43 = ext_0(*s_3, *(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(1)]), _S32, kernelContext_11);

					*s_3 = _S43;

#line 204
					sp_10 = sp_9;

#line 200
				} else {
					if (tu_0 != tw_0) {
#line 207
						return int(0);
					} else {
#line 209
						if (tu_0 == int(2)) {
#line 209
							_S39 = true;

#line 209
						} else {
#line 209
							_S39 = tu_0 == int(3);

#line 209
						}

#line 209
						bool _S44;

#line 209
						if (_S39) {
#line 210
							if ((*(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(2)])) != (*(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(2)]))) {
#line 210
								_S44 = true;

#line 210
							} else {
#line 210
								_S44 = (*(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(3)])) != (*(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(3)]));

#line 210
							}

#line 210
							if (_S44) {
#line 211
								return int(0);
							}

#line 211
							sp_10 = sp_9;

#line 209
						} else {
							if (tu_0 == int(4)) {
#line 214
								_S44 = true;

#line 214
							} else {
#line 214
								_S44 = tu_0 == int(5);

#line 214
							}

#line 214
							if (_S44) {
#line 215
								if ((*(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(1)])) != (*(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(1)]))) {
#line 216
									return int(0);
								}

#line 216
								sp_10 = sp_9;

#line 214
							} else {
								if (tu_0 == int(7)) {
#line 220
									if ((_S31 + int(4)) > (*(&(kernelContext_11->globalParams_0->R_0)[int(16)]))) {
#line 220
										die_0(int(1), kernelContext_11);

										return int(0);
									}
									if (((*(&(kernelContext_11->globalParams_0->R_0)[int(14)])) & int(2)) == int(0)) {
#line 225
										*(&(kernelContext_11->globalParams_0->S_0)[_S31]) = *(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(3)]);
										*(&(kernelContext_11->globalParams_0->S_0)[_S33]) = *(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(3)]);
										*(&(kernelContext_11->globalParams_0->S_0)[_S31 + int(2)]) = *(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(2)]);
										*(&(kernelContext_11->globalParams_0->S_0)[_S31 + int(3)]) = *(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(2)]);

#line 224
									} else {
										*(&(kernelContext_11->globalParams_0->S_0)[_S31]) = *(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(2)]);
										*(&(kernelContext_11->globalParams_0->S_0)[_S33]) = *(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(2)]);
										*(&(kernelContext_11->globalParams_0->S_0)[_S31 + int(2)]) = *(&(kernelContext_11->globalParams_0->H_0)[_S32 + int(3)]);
										*(&(kernelContext_11->globalParams_0->S_0)[_S31 + int(3)]) = *(&(kernelContext_11->globalParams_0->H_0)[_S34 + int(3)]);

#line 224
									}

#line 224
									sp_10 = sp_9 + int(2);

#line 219
								} else {
#line 219
									sp_10 = sp_9;

#line 219
								}

#line 214
							}

#line 209
						}

#line 206
					}

#line 200
				}

#line 194
			}

#line 191
		}

#line 191
		sp_8 = sp_10;

#line 185
	}

#line 244
	return int(1);
}

#line 53
static int64_t ld64_0(int32_t a_0, KernelContext_0 *kernelContext_12) {
#line 54
	return int64_t(uint64_t(uint32_t(*(&(kernelContext_12->globalParams_0->H_0)[a_0]))) | (uint64_t(uint32_t(*(&(kernelContext_12->globalParams_0->H_0)[a_0 + int(1)]))) << int(32)));
}

#line 62
static double ldf_0(int32_t a_1, KernelContext_0 *kernelContext_13) {
#line 63
	return (U32_asdouble((uint32_t(*(&(kernelContext_13->globalParams_0->H_0)[a_1]))), (uint32_t(*(&(kernelContext_13->globalParams_0->H_0)[a_1 + int(1)])))));
}

static void stf_0(int32_t a_2, double x_2, KernelContext_0 *kernelContext_14) {
#line 67
	uint32_t lo_0;
	uint32_t hi_0;
	F64_asuint((x_2), (&lo_0), (&hi_0));
	*(&(kernelContext_14->globalParams_0->H_0)[a_2]) = int32_t(lo_0);
	*(&(kernelContext_14->globalParams_0->H_0)[a_2 + int(1)]) = int32_t(hi_0);
	return;
}

#line 816
static int32_t arith_0(int32_t aop_0, int32_t x_3, int32_t y_0, KernelContext_0 *kernelContext_15) {
#line 817
	int32_t *_S45 = (&(kernelContext_15->globalParams_0->H_0)[x_3]);

#line 817
	int32_t tx_0 = *_S45;
	int32_t ty_0 = *(&(kernelContext_15->globalParams_0->H_0)[y_0]);

	bool _S46 = (*_S45) == int(2);

#line 820
	bool _S47;

#line 820
	if (_S46) {
#line 820
		_S47 = true;

#line 820
	} else {
#line 820
		_S47 = tx_0 == int(3);

#line 820
	}

#line 820
	if (_S47) {
#line 820
		_S47 = tx_0 == ty_0;

#line 820
	} else {
#line 820
		_S47 = false;

#line 820
	}

#line 820
	int32_t r_1;

#line 820
	if (_S47) {
#line 821
		bool _S48 = aop_0 == int(4);

#line 821
		if (_S48) {
#line 821
			_S47 = true;

#line 821
		} else {
#line 821
			_S47 = aop_0 == int(5);

#line 821
		}

#line 821
		if (_S47) {
#line 821
			int32_t _S49 = mk_0(int(4), kernelContext_15);

			if (_S46) {
#line 823
				int64_t _S50 = ld64_0(x_3 + int(2), kernelContext_15);

#line 823
				int64_t _S51 = ld64_0(y_0 + int(2), kernelContext_15);

				int32_t *_S52 = (&(kernelContext_15->globalParams_0->H_0)[_S49 + int(1)]);

#line 826
				if (_S48) {
#line 826
					if (_S50 < _S51) {
#line 826
						r_1 = int(1);

#line 826
					} else {
#line 826
						r_1 = int(0);

#line 826
					}

#line 826
				} else {
#line 826
					if (_S50 <= _S51) {
#line 826
						r_1 = int(1);

#line 826
					} else {
#line 826
						r_1 = int(0);

#line 826
					}

#line 826
				}

#line 826
				*_S52 = r_1;

#line 823
			} else {
#line 823
				double _S53 = ldf_0(x_3 + int(2), kernelContext_15);

#line 823
				double _S54 = ldf_0(y_0 + int(2), kernelContext_15);

#line 830
				int32_t *_S55 = (&(kernelContext_15->globalParams_0->H_0)[_S49 + int(1)]);

#line 830
				if (_S48) {
#line 830
					if (_S53 < _S54) {
#line 830
						r_1 = int(1);

#line 830
					} else {
#line 830
						r_1 = int(0);

#line 830
					}

#line 830
				} else {
#line 830
					if (_S53 <= _S54) {
#line 830
						r_1 = int(1);

#line 830
					} else {
#line 830
						r_1 = int(0);

#line 830
					}

#line 830
				}

#line 830
				*_S55 = r_1;

#line 823
			}

#line 823
			r_1 = _S49;

#line 821
		} else {
#line 833
			if (_S46) {
#line 833
				int32_t _S56 = mk_0(int(2), kernelContext_15);

				int32_t a_3 = *(&(kernelContext_15->globalParams_0->H_0)[x_3 + int(2)]);
				int32_t b_1 = *(&(kernelContext_15->globalParams_0->H_0)[y_0 + int(2)]);

				if (aop_0 == int(1)) {
#line 838
					r_1 = int32_t(uint32_t(a_3) + uint32_t(b_1));

#line 838
				} else {
					if (aop_0 == int(2)) {
#line 841
						r_1 = int32_t(uint32_t(a_3) - uint32_t(b_1));

#line 841
					} else {
						if (aop_0 == int(3)) {
#line 844
							r_1 = int32_t(uint32_t(a_3) * uint32_t(b_1));

#line 844
						} else {
							if (b_1 == int(0)) {
#line 847
								r_1 = int(0);

#line 847
							} else {
								if (a_3 == int(-2147483648)) {
#line 850
									_S47 = b_1 == int(-1);

#line 850
								} else {
#line 850
									_S47 = false;

#line 850
								}

#line 850
								if (_S47) {
#line 851
									if (aop_0 == int(6)) {
#line 851
										r_1 = a_3;

#line 851
									} else {
#line 851
										r_1 = int(0);

#line 851
									}

#line 850
								} else {
									if (aop_0 == int(6)) {
#line 856
										int32_t _S57 = a_3 / b_1;

#line 856
										r_1 = _S57;

#line 855
									} else {
										int32_t _S58 = a_3 % b_1;

#line 858
										r_1 = _S58;

#line 855
									}

#line 850
								}

#line 847
							}

#line 844
						}

#line 841
					}

#line 838
				}

#line 865
				*(&(kernelContext_15->globalParams_0->H_0)[_S56 + int(2)]) = r_1;
				int32_t *_S59 = (&(kernelContext_15->globalParams_0->H_0)[_S56 + int(3)]);

#line 866
				if (r_1 < int(0)) {
#line 866
					r_1 = int(-1);

#line 866
				} else {
#line 866
					r_1 = int(0);

#line 866
				}

#line 866
				*_S59 = r_1;

#line 866
				r_1 = _S56;

#line 833
			} else {
#line 868
				if (aop_0 == int(6)) {
#line 868
					_S47 = true;

#line 868
				} else {
#line 868
					_S47 = aop_0 == int(7);

#line 868
				}

#line 868
				if (_S47) {
#line 868
					r_1 = int(0);

#line 868
				} else {
#line 868
					int32_t _S60 = mk_0(int(3), kernelContext_15);

#line 868
					double _S61 = ldf_0(x_3 + int(2), kernelContext_15);

#line 868
					double _S62 = ldf_0(y_0 + int(2), kernelContext_15);

#line 874
					double _S63 = _S61 * _S62;

#line 874
					double q_0;
					if (aop_0 == int(1)) {
#line 875
						q_0 = _S61 + _S62;

#line 875
					} else {
#line 875
						q_0 = _S63;

#line 875
					}

					if (aop_0 == int(2)) {
#line 878
						q_0 = _S61 - _S62;

#line 878
					}

#line 878
					stf_0(_S60 + int(2), q_0, kernelContext_15);

#line 878
					r_1 = _S60;

#line 868
				}

#line 833
			}

#line 821
		}

#line 820
	} else {
#line 820
		r_1 = int(0);

#line 820
	}

#line 886
	return r_1;
}

#line 1394
static int32_t dfs_0(int32_t resume_0, KernelContext_0 *kernelContext_16) {
#line 1394
	bool _S64;

#line 1394
	GlobalParams_0 *_S65;
	int32_t _S66 = *(&(kernelContext_16->globalParams_0->R_0)[int(25)]);
	int32_t _S67 = *(&(kernelContext_16->globalParams_0->R_0)[int(26)]);
	int32_t _S68 = *(&(kernelContext_16->globalParams_0->R_0)[int(27)]);
	int32_t _S69 = *(&(kernelContext_16->globalParams_0->R_0)[int(30)]);

	int32_t pc_2 = int(0);

	*(&(kernelContext_16->globalParams_0->R_0)[int(11)]) = int(0);
	int32_t s0_0 = int(0);

#line 1403
	int32_t go_0 = int(1);

#line 1403
	int32_t bt_0 = resume_0;

#line 1403
	int32_t gs_0 = _S66;

#line 1403
	int32_t vars_0 = _S68;

#line 1403
	int32_t lg_0 = _S67;
	for (;;) {
#line 1404
		bool _S70;

#line 1404
		if (go_0 == int(1)) {
#line 1404
			_S70 = (*(&(kernelContext_16->globalParams_0->R_0)[int(1)])) == int(0);

#line 1404
		} else {
#line 1404
			_S70 = false;

#line 1404
		}

#line 1404
		if (_S70) {
		} else {
#line 1404
			break;
		}

#line 1404
		int32_t go_1;

#line 1404
		int32_t gs_1;

#line 1404
		int32_t bt_1;

#line 1404
		int32_t vars_1;

#line 1404
		int32_t lg_1;
		if (bt_0 == int(1)) {
			if ((*(&(kernelContext_16->globalParams_0->R_0)[int(28)])) == int(0)) {
#line 1407
				go_1 = int(0);

#line 1407
				gs_1 = gs_0;

#line 1407
				vars_1 = vars_0;

#line 1407
				lg_1 = lg_0;

#line 1407
			} else {
				*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(28)]) - int(6);
				int32_t k_2 = *(&(kernelContext_16->globalParams_0->R_0)[int(28)]);
				for (;;) {
#line 1412
					int32_t *_S71 = (&(kernelContext_16->globalParams_0->R_0)[int(29)]);

#line 1412
					int32_t _S72 = k_2 + int(2);

#line 1412
					_S65 = kernelContext_16->globalParams_0;

#line 1412
					if ((*_S71) > (*(&(kernelContext_16->globalParams_0->CP_0)[_S72]))) {
					} else {
#line 1412
						break;
					}

#line 1413
					*(&(kernelContext_16->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(29)]) - int(1);
					*(&(kernelContext_16->globalParams_0->B_0)[*(&(kernelContext_16->globalParams_0->TR_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(29)])])]) = int(0);

#line 1412
				}

				*(&(kernelContext_16->globalParams_0->R_0)[int(0)]) = *(&(_S65->CP_0)[k_2 + int(3)]);
				int32_t _S73 = *(&(_S65->CP_0)[k_2 + int(4)]);
				int32_t _S74 = *(&(_S65->CP_0)[k_2 + int(5)]);

#line 1418
				int32_t _S75 = push_0(*(&(_S65->CP_0)[k_2]), *(&(_S65->CP_0)[k_2 + int(1)]), kernelContext_16);

#line 1418
				go_1 = go_0;

#line 1418
				gs_1 = _S75;

#line 1418
				vars_1 = _S74;

#line 1418
				lg_1 = _S73;

#line 1407
			}

#line 1407
			bt_1 = int(0);

#line 1405
		} else {
#line 1422
			if (gs_0 == int(0)) {
#line 1422
				int32_t _S76 = alloc_0(int(4), kernelContext_16);

				*(&(kernelContext_16->globalParams_0->H_0)[_S76]) = int(0);
				*(&(kernelContext_16->globalParams_0->H_0)[_S76 + int(1)]) = int(0);
				*(&(kernelContext_16->globalParams_0->H_0)[_S76 + int(2)]) = vars_0;
				*(&(kernelContext_16->globalParams_0->H_0)[_S76 + int(3)]) = lg_0;
				*(&(kernelContext_16->globalParams_0->R_0)[int(12)]) = _S76;
				*(&(kernelContext_16->globalParams_0->R_0)[int(11)]) = int(1);

#line 1429
				go_1 = int(0);

#line 1429
				bt_1 = bt_0;

#line 1429
				gs_1 = gs_0;

#line 1429
				vars_1 = vars_0;

#line 1429
				lg_1 = lg_0;

#line 1422
			} else {
#line 1432
				if ((*(&(kernelContext_16->globalParams_0->R_0)[int(2)])) == int(0)) {
#line 1432
					die_0(int(2), kernelContext_16);

					return int(0);
				}
				*(&(kernelContext_16->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(2)]) - int(1);
				int32_t *_S77 = (&(kernelContext_16->globalParams_0->H_0)[gs_0]);

#line 1437
				pc_2 = *_S77;
				int32_t gs_2 = *(&(kernelContext_16->globalParams_0->H_0)[gs_0 + int(1)]);
				int32_t *_S78 = (&(kernelContext_16->globalParams_0->W_0)[*_S77]);

#line 1439
				int32_t op_0 = *_S78;
				pc_2 = *_S77 + int(1);
				if ((*_S78) == int(1)) {
#line 1441
					bt_1 = bt_0;

#line 1441
					go_1 = gs_2;

#line 1441
					gs_1 = vars_0;

#line 1441
					vars_1 = lg_0;

#line 1441
				} else {
					if (op_0 == int(2)) {
#line 1444
						bt_1 = int(1);

#line 1444
						go_1 = gs_2;

#line 1444
						gs_1 = vars_0;

#line 1444
						vars_1 = lg_0;

#line 1444
					} else {
#line 1444
						bool _S79;

						if (op_0 == int(3)) {
#line 1447
							_S79 = true;

#line 1447
						} else {
#line 1447
							_S79 = op_0 == int(4);

#line 1447
						}

#line 1447
						if (_S79) {
#line 1447
							int32_t _S80 = inst_0(&pc_2, _S69, kernelContext_16);

#line 1447
							int32_t _S81 = inst_0(&pc_2, _S69, kernelContext_16);

							int32_t _S82 = *(&(kernelContext_16->globalParams_0->R_0)[int(29)]);

#line 1450
							int32_t _S83 = unify_0(_S80, _S81, &s0_0, kernelContext_16);

							if (op_0 == int(4)) {
#line 1453
								for (;;) {
#line 1453
									if ((*(&(kernelContext_16->globalParams_0->R_0)[int(29)])) > _S82) {
									} else {
#line 1453
										break;
									}

#line 1454
									*(&(kernelContext_16->globalParams_0->R_0)[int(29)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(29)]) - int(1);
									*(&(kernelContext_16->globalParams_0->B_0)[*(&(kernelContext_16->globalParams_0->TR_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(29)])])]) = int(0);

#line 1453
								}

								if (_S83 == int(1)) {
#line 1457
									bt_1 = int(1);

#line 1457
								} else {
#line 1457
									bt_1 = bt_0;

#line 1457
								}

#line 1452
							} else {
#line 1461
								if (_S83 == int(0)) {
#line 1461
									bt_1 = int(1);

#line 1461
								} else {
#line 1461
									bt_1 = bt_0;

#line 1461
								}

#line 1452
							}

#line 1452
							go_1 = gs_2;

#line 1452
							gs_1 = vars_0;

#line 1452
							vars_1 = lg_0;

#line 1447
						} else {
#line 1466
							if (op_0 == int(5)) {
#line 1467
								int32_t g2_0 = pc_2 + int(1) + *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
								int32_t _S84 = pc_2 + int(1);

#line 1468
								pc_2 = _S84;

#line 1468
								int32_t _S85 = push_0(g2_0, gs_2, kernelContext_16);

#line 1468
								int32_t _S86 = push_0(_S84, _S85, kernelContext_16);

#line 1468
								bt_1 = bt_0;

#line 1468
								go_1 = _S86;

#line 1468
								gs_1 = vars_0;

#line 1468
								vars_1 = lg_0;

#line 1466
							} else {
								if (op_0 == int(6)) {
#line 1472
									int32_t g2_1 = pc_2 + int(1) + *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
									pc_2 = pc_2 + int(1);
									if ((*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) + int(6)) > (*(&(kernelContext_16->globalParams_0->R_0)[int(32)]))) {
#line 1474
										die_0(int(1), kernelContext_16);

										return int(0);
									}
									*(&(kernelContext_16->globalParams_0->CP_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(28)])]) = g2_1;
									*(&(kernelContext_16->globalParams_0->CP_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) + int(1)]) = gs_2;
									*(&(kernelContext_16->globalParams_0->CP_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) + int(2)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(29)]);
									*(&(kernelContext_16->globalParams_0->CP_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) + int(3)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(0)]);
									*(&(kernelContext_16->globalParams_0->CP_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) + int(4)]) = lg_0;
									*(&(kernelContext_16->globalParams_0->CP_0)[*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) + int(5)]) = vars_0;
									*(&(kernelContext_16->globalParams_0->R_0)[int(28)]) = *(&(kernelContext_16->globalParams_0->R_0)[int(28)]) + int(6);

#line 1484
									int32_t _S87 = push_0(pc_2, gs_2, kernelContext_16);

#line 1484
									bt_1 = bt_0;

#line 1484
									go_1 = _S87;

#line 1484
									gs_1 = vars_0;

#line 1484
									vars_1 = lg_0;

#line 1471
								} else {
#line 1487
									if (op_0 == int(8)) {
#line 1488
										int32_t aop_1 = *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
										pc_2 = pc_2 + int(1);

#line 1489
										int32_t _S88 = inst_0(&pc_2, _S69, kernelContext_16);

#line 1489
										int32_t _S89 = walk_0(_S88, int(0), kernelContext_16);

#line 1489
										int32_t _S90 = inst_0(&pc_2, _S69, kernelContext_16);

#line 1489
										int32_t _S91 = walk_0(_S90, int(0), kernelContext_16);

#line 1489
										int32_t _S92 = inst_0(&pc_2, _S69, kernelContext_16);

#line 1489
										int32_t _S93 = arith_0(aop_1, _S89, _S91, kernelContext_16);

#line 1494
										if (_S93 == int(0)) {
#line 1494
											bt_1 = int(1);

#line 1494
										} else {
#line 1494
											int32_t _S94 = unify_0(_S92, _S93, &s0_0, kernelContext_16);

											if (_S94 == int(0)) {
#line 1498
												bt_1 = int(1);

#line 1498
											} else {
#line 1498
												bt_1 = bt_0;

#line 1498
											}

#line 1494
										}

#line 1494
										go_1 = vars_0;

#line 1494
										gs_1 = lg_0;

#line 1487
									} else {
#line 1487
										bool _S95;

#line 1503
										if (op_0 == int(9)) {
#line 1503
											int32_t _S96 = alloc_0(int(4), kernelContext_16);

											*(&(kernelContext_16->globalParams_0->H_0)[_S96]) = *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
											int32_t _S97 = _S96 + int(1);

#line 1506
											*(&(kernelContext_16->globalParams_0->H_0)[_S97]) = *(&(kernelContext_16->globalParams_0->W_0)[pc_2 + int(1)]);
											pc_2 = pc_2 + int(2);
											int32_t *_S98 = (&(kernelContext_16->globalParams_0->H_0)[_S97]);

#line 1508
											int32_t n_1 = *_S98;

#line 1508
											int32_t _S99 = alloc_0(*_S98 + int(1), kernelContext_16);

											*(&(kernelContext_16->globalParams_0->H_0)[_S96 + int(2)]) = _S99;

#line 1510
											go_1 = int(0);

											for (;;) {
#line 1512
												if (go_1 < n_1) {
#line 1512
													_S95 = (*(&(kernelContext_16->globalParams_0->R_0)[int(1)])) == int(0);

#line 1512
												} else {
#line 1512
													_S95 = false;

#line 1512
												}

#line 1512
												if (_S95) {
												} else {
#line 1512
													break;
												}

#line 1512
												int32_t _S100 = inst_0(&pc_2, _S69, kernelContext_16);

												*(&(kernelContext_16->globalParams_0->H_0)[_S99 + go_1]) = _S100;

#line 1514
												go_1 = go_1 + int(1);

#line 1512
											}

#line 1517
											*(&(kernelContext_16->globalParams_0->H_0)[_S96 + int(3)]) = lg_0;

#line 1517
											bt_1 = bt_0;

#line 1517
											go_1 = vars_0;

#line 1517
											gs_1 = _S96;

#line 1503
										} else {
#line 1520
											if (op_0 == int(10)) {
#line 1520
												int32_t _S101 = alloc_0(int(3), kernelContext_16);

												*(&(kernelContext_16->globalParams_0->H_0)[_S101]) = *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
												pc_2 = pc_2 + int(1);

#line 1523
												int32_t _S102 = inst_0(&pc_2, _S69, kernelContext_16);

												int32_t *_S103 = (&(kernelContext_16->globalParams_0->H_0)[_S101 + int(1)]);

#line 1525
												int32_t _S104 = walk_0(_S102, int(0), kernelContext_16);

#line 1525
												*_S103 = _S104;
												*(&(kernelContext_16->globalParams_0->H_0)[_S101 + int(2)]) = vars_0;

#line 1526
												bt_1 = bt_0;

#line 1526
												go_1 = _S101;

#line 1520
											} else {
#line 1529
												if (op_0 == int(11)) {
#line 1530
													int32_t _S105 = *(&(kernelContext_16->globalParams_0->W_0)[pc_2]);
													pc_2 = pc_2 + int(1);

#line 1531
													int32_t _S106 = inst_0(&pc_2, _S69, kernelContext_16);

#line 1531
													go_1 = vars_0;

													for (;;) {
#line 1534
														bool _S107 = go_1 != int(0);

#line 1534
														_S64 = _S107;

#line 1534
														if (_S107) {
#line 1534
															_S95 = (*(&(kernelContext_16->globalParams_0->H_0)[go_1])) != _S105;

#line 1534
														} else {
#line 1534
															_S95 = false;

#line 1534
														}

#line 1534
														if (_S95) {
														} else {
#line 1534
															break;
														}

#line 1534
														go_1 = *(&(kernelContext_16->globalParams_0->H_0)[go_1 + int(2)]);

#line 1534
													}

													if (_S64) {
#line 1538
														gs_1 = *(&(kernelContext_16->globalParams_0->H_0)[go_1 + int(1)]);

#line 1538
													} else {
#line 1538
														gs_1 = int(16);

#line 1538
													}

#line 1538
													int32_t _S108 = unify_0(_S106, gs_1, &s0_0, kernelContext_16);

													if (_S108 == int(0)) {
#line 1542
														bt_1 = int(1);

#line 1542
													} else {
#line 1542
														bt_1 = bt_0;

#line 1542
													}

#line 1529
												} else {
#line 1529
													die_0(int(3), kernelContext_16);

#line 1547
													return int(0);
												}

#line 1547
												go_1 = vars_0;

#line 1520
											}

#line 1520
											gs_1 = lg_0;

#line 1503
										}

#line 1487
									}

#line 1397
									int32_t _S109 = go_1;

#line 1396
									int32_t _S110 = gs_1;

#line 1396
									go_1 = gs_2;

#line 1396
									gs_1 = _S109;

#line 1396
									vars_1 = _S110;

#line 1471
								}

#line 1466
							}

#line 1447
						}

#line 1444
					}

#line 1441
				}

#line 1395
				int32_t _S111 = go_1;

				int32_t _S112 = gs_1;

#line 1396
				int32_t _S113 = vars_1;

#line 1396
				go_1 = go_0;

#line 1396
				gs_1 = _S111;

#line 1396
				vars_1 = _S112;

#line 1396
				lg_1 = _S113;

#line 1422
			}

#line 1405
		}

#line 1405
		go_0 = go_1;

#line 1405
		bt_0 = bt_1;

#line 1405
		gs_0 = gs_1;

#line 1405
		vars_0 = vars_1;

#line 1405
		lg_0 = lg_1;

#line 1404
	}

#line 1560
	*(&(kernelContext_16->globalParams_0->R_0)[int(25)]) = gs_0;
	*(&(kernelContext_16->globalParams_0->R_0)[int(26)]) = lg_0;
	*(&(kernelContext_16->globalParams_0->R_0)[int(27)]) = vars_0;
	return int(0);
}

#line 378
static int32_t sn_0(int32_t kind_1, KernelContext_0 *kernelContext_17) {
#line 378
	int32_t _S114 = alloc_0(int(10), kernelContext_17);

#line 378
	int32_t i_3 = int(0);

	for (;;) {
#line 381
		if (i_3 < int(10)) {
		} else {
#line 381
			break;
		}

#line 382
		*(&(kernelContext_17->globalParams_0->H_0)[_S114 + i_3]) = int(0);

#line 382
		i_3 = i_3 + int(1);

#line 381
	}

	*(&(kernelContext_17->globalParams_0->H_0)[_S114]) = kind_1;
	return _S114;
}

#line 419
static int32_t imm_0(int32_t a_4, KernelContext_0 *kernelContext_18) {
#line 419
	int32_t _S115 = sn_0(int(3), kernelContext_18);

	*(&(kernelContext_18->globalParams_0->H_0)[_S115 + int(2)]) = a_4;
	return _S115;
}

#line 389
static void cp_0(int32_t d_1, int32_t src_0, int32_t n_2, KernelContext_0 *kernelContext_19) {
#line 389
	int32_t i_4 = int(0);

	for (;;) {
#line 391
		if (i_4 < n_2) {
		} else {
#line 391
			break;
		}

#line 392
		*(&(kernelContext_19->globalParams_0->H_0)[d_1 + i_4]) = *(&(kernelContext_19->globalParams_0->H_0)[src_0 + i_4]);

#line 392
		i_4 = i_4 + int(1);

#line 391
	}

	return;
}

#line 425
static int32_t dup_state_0(int32_t st_0, KernelContext_0 *kernelContext_20) {
#line 425
	int32_t _S116 = alloc_0(int(4), kernelContext_20);

#line 425
	cp_0(_S116, st_0, int(4), kernelContext_20);

	return _S116;
}

#line 526
static int32_t copy_term_0(int32_t t0_2, int32_t s_4, int32_t st_1, int32_t store_0, KernelContext_0 *kernelContext_21) {
#line 526
	GlobalParams_0 *_S117;

	*(&(kernelContext_21->globalParams_0->S_0)[int(0)]) = int(8);
	*(&(kernelContext_21->globalParams_0->S_0)[int(1)]) = t0_2;

#line 529
	int32_t sp_11 = int(1);
	for (;;) {
#line 530
		bool _S118;

#line 530
		if (sp_11 > int(0)) {
#line 530
			_S118 = (*(&(kernelContext_21->globalParams_0->R_0)[int(1)])) == int(0);

#line 530
		} else {
#line 530
			_S118 = false;

#line 530
		}

#line 530
		if (_S118) {
		} else {
#line 530
			break;
		}

#line 531
		int32_t sp_12 = sp_11 - int(1);
		int32_t _S119 = int(2) * sp_12;

#line 532
		int32_t hole_1 = *(&(kernelContext_21->globalParams_0->S_0)[_S119]);
		int32_t _S120 = _S119 + int(1);

#line 533
		int32_t _S121 = walk_0(*(&(kernelContext_21->globalParams_0->S_0)[_S120]), s_4, kernelContext_21);

#line 533
		int32_t i_5;

#line 533
		int32_t found_0;

#line 533
		int32_t r_2;

		if ((*(&(kernelContext_21->globalParams_0->H_0)[_S121])) == int(1)) {
#line 535
			i_5 = int(0);

#line 535
			found_0 = int(0);

#line 535
			r_2 = _S121;

			for (;;) {
#line 538
				_S117 = kernelContext_21->globalParams_0;

#line 538
				bool _S122;

#line 538
				if (i_5 < (*(&(kernelContext_21->globalParams_0->R_0)[int(6)]))) {
#line 538
					_S122 = found_0 == int(0);

#line 538
				} else {
#line 538
					_S122 = false;

#line 538
				}

#line 538
				if (_S122) {
				} else {
#line 538
					break;
				}

#line 539
				int32_t _S123 = int(2) * i_5;

#line 539
				if ((*(&(kernelContext_21->globalParams_0->MP_0)[_S123])) == _S121) {
#line 540
					int32_t *_S124 = (&(kernelContext_21->globalParams_0->MP_0)[_S123 + int(1)]);

#line 540
					found_0 = int(1);

#line 540
					r_2 = *_S124;

#line 539
				}

#line 539
				i_5 = i_5 + int(1);

#line 538
			}

#line 538
			int32_t r_3;

#line 545
			if (found_0 == int(0)) {
#line 546
				if ((int(2) * *(&(_S117->R_0)[int(6)]) + int(2)) > (*(&(_S117->R_0)[int(20)]))) {
#line 546
					die_0(int(1), kernelContext_21);

					return int(16);
				}

#line 548
				int32_t _S125 = mk_0(int(1), kernelContext_21);

				if (store_0 != int(0)) {
#line 552
					*(&(kernelContext_21->globalParams_0->H_0)[_S125 + int(1)]) = int32_t(uint32_t(*(&(_S117->R_0)[int(6)])) | 2147483648U);

#line 551
				} else {
					int32_t _S126 = st_1 + int(1);

#line 554
					*(&(kernelContext_21->globalParams_0->H_0)[_S125 + int(1)]) = *(&(kernelContext_21->globalParams_0->H_0)[_S126]);
					*(&(kernelContext_21->globalParams_0->H_0)[_S126]) = *(&(kernelContext_21->globalParams_0->H_0)[_S126]) + int(1);

#line 551
				}

#line 557
				*(&(kernelContext_21->globalParams_0->MP_0)[int(2) * *(&(_S117->R_0)[int(6)])]) = _S121;
				*(&(kernelContext_21->globalParams_0->MP_0)[int(2) * *(&(_S117->R_0)[int(6)]) + int(1)]) = _S125;
				*(&(_S117->R_0)[int(6)]) = *(&(_S117->R_0)[int(6)]) + int(1);

#line 559
				r_3 = _S125;

#line 545
			} else {
#line 545
				r_3 = r_2;

#line 545
			}

#line 545
			r_2 = r_3;

#line 545
			sp_11 = sp_12;

#line 535
		} else {
#line 563
			if ((*(&(kernelContext_21->globalParams_0->H_0)[_S121])) == int(7)) {
#line 564
				if ((_S119 + int(4)) > (*(&(kernelContext_21->globalParams_0->R_0)[int(16)]))) {
#line 564
					die_0(int(1), kernelContext_21);

					return int(16);
				}

#line 566
				int32_t _S127 = mk_0(int(7), kernelContext_21);

				*(&(kernelContext_21->globalParams_0->S_0)[_S119]) = _S127 + int(3);
				*(&(kernelContext_21->globalParams_0->S_0)[_S120]) = *(&(kernelContext_21->globalParams_0->H_0)[_S121 + int(3)]);
				*(&(kernelContext_21->globalParams_0->S_0)[_S119 + int(2)]) = _S127 + int(2);
				*(&(kernelContext_21->globalParams_0->S_0)[_S119 + int(3)]) = *(&(kernelContext_21->globalParams_0->H_0)[_S121 + int(2)]);
				int32_t _S128 = sp_12 + int(2);

#line 574
				i_5 = _S127;

#line 574
				found_0 = _S128;

#line 563
			} else {
#line 563
				i_5 = _S121;

#line 563
				found_0 = sp_12;

#line 563
			}

#line 563
			r_2 = i_5;

#line 563
			sp_11 = found_0;

#line 535
		}

#line 577
		*(&(kernelContext_21->globalParams_0->H_0)[hole_1]) = r_2;

#line 530
	}

#line 579
	return *(&(kernelContext_21->globalParams_0->H_0)[int(8)]);
}

#line 731
static int32_t wait1_0(int32_t e_0, int32_t seen_0, int32_t f_0, KernelContext_0 *kernelContext_22) {
#line 731
	int32_t _S129 = sn_0(int(7), kernelContext_22);

#line 731
	int32_t _S130 = alloc_0(int(1), kernelContext_22);

	*(&(kernelContext_22->globalParams_0->H_0)[_S129 + int(8)]) = _S130;
	*(&(kernelContext_22->globalParams_0->H_0)[_S129 + int(9)]) = int(1);

#line 735
	int32_t _S131 = alloc_0(int(3), kernelContext_22);

	*(&(kernelContext_22->globalParams_0->H_0)[_S131]) = e_0;
	*(&(kernelContext_22->globalParams_0->H_0)[_S131 + int(1)]) = seen_0;
	*(&(kernelContext_22->globalParams_0->H_0)[_S131 + int(2)]) = f_0;
	*(&(kernelContext_22->globalParams_0->H_0)[_S130]) = _S131;
	return _S129;
}

#line 437
static void kput_0(int32_t x_4, KernelContext_0 *kernelContext_23) {
#line 438
	if ((*(&(kernelContext_23->globalParams_0->R_0)[int(4)])) > (*(&(kernelContext_23->globalParams_0->R_0)[int(19)]) - int(1))) {
#line 438
		die_0(int(1), kernelContext_23);

		return;
	}
	*(&(kernelContext_23->globalParams_0->K_0)[*(&(kernelContext_23->globalParams_0->R_0)[int(4)])]) = x_4;
	*(&(kernelContext_23->globalParams_0->R_0)[int(4)]) = *(&(kernelContext_23->globalParams_0->R_0)[int(4)]) + int(1);
	return;
}

#line 446
static void key_term_0(int32_t t0_3, int32_t s_5, KernelContext_0 *kernelContext_24) {
#line 446
	GlobalParams_0 *_S132;

	*(&(kernelContext_24->globalParams_0->S_0)[int(0)]) = t0_3;

#line 448
	int32_t sp_13 = int(1);
	for (;;) {
#line 449
		bool _S133;

#line 449
		if (sp_13 > int(0)) {
#line 449
			_S133 = (*(&(kernelContext_24->globalParams_0->R_0)[int(1)])) == int(0);

#line 449
		} else {
#line 449
			_S133 = false;

#line 449
		}

#line 449
		if (_S133) {
		} else {
#line 449
			break;
		}

#line 450
		int32_t sp_14 = sp_13 - int(1);

#line 450
		int32_t _S134 = walk_0(*(&(kernelContext_24->globalParams_0->S_0)[sp_14]), s_5, kernelContext_24);

		int32_t *_S135 = (&(kernelContext_24->globalParams_0->H_0)[_S134]);

#line 452
		int32_t tag_1 = *_S135;

#line 452
		kput_0(*_S135, kernelContext_24);

#line 452
		int32_t sp_15;

#line 452
		bool _S136;

#line 452
		bool _S137;

		if (tag_1 == int(1)) {
#line 454
			sp_15 = int(0);

			for (;;) {
#line 456
				_S132 = kernelContext_24->globalParams_0;

#line 456
				if (sp_15 < (*(&(kernelContext_24->globalParams_0->R_0)[int(5)]))) {
#line 456
					_S136 = sp_15 < int(1024);

#line 456
				} else {
#line 456
					_S136 = false;

#line 456
				}

#line 456
				if (_S136) {
#line 456
					_S137 = (*(&(kernelContext_24->globalParams_0->KV_0)[sp_15])) != _S134;

#line 456
				} else {
#line 456
					_S137 = false;

#line 456
				}

#line 456
				if (_S137) {
				} else {
#line 456
					break;
				}

#line 456
				sp_15 = sp_15 + int(1);

#line 456
			}

			if (sp_15 == (*(&(_S132->R_0)[int(5)]))) {
#line 460
				if (sp_15 < int(1024)) {
#line 461
					*(&(kernelContext_24->globalParams_0->KV_0)[sp_15]) = _S134;

#line 460
				}

				*(&(_S132->R_0)[int(5)]) = *(&(_S132->R_0)[int(5)]) + int(1);

#line 459
			}

#line 459
			kput_0(sp_15, kernelContext_24);

#line 459
			sp_15 = sp_14;

#line 454
		} else {
#line 467
			if (tag_1 == int(2)) {
#line 467
				_S136 = true;

#line 467
			} else {
#line 467
				_S136 = tag_1 == int(3);

#line 467
			}

#line 467
			if (_S136) {
#line 467
				kput_0(*(&(kernelContext_24->globalParams_0->H_0)[_S134 + int(2)]), kernelContext_24);

#line 467
				kput_0(*(&(kernelContext_24->globalParams_0->H_0)[_S134 + int(3)]), kernelContext_24);

#line 467
				sp_15 = sp_14;

#line 467
			} else {
				if (tag_1 == int(4)) {
#line 471
					_S137 = true;

#line 471
				} else {
#line 471
					_S137 = tag_1 == int(5);

#line 471
				}

#line 471
				if (_S137) {
#line 471
					kput_0(*(&(kernelContext_24->globalParams_0->H_0)[_S134 + int(1)]), kernelContext_24);

#line 471
					sp_15 = sp_14;

#line 471
				} else {
					if (tag_1 == int(7)) {
#line 475
						int32_t _S138 = sp_14 + int(2);

#line 475
						if (_S138 > (*(&(kernelContext_24->globalParams_0->R_0)[int(16)]))) {
#line 475
							die_0(int(1), kernelContext_24);

							return;
						}
						*(&(kernelContext_24->globalParams_0->S_0)[sp_14]) = *(&(kernelContext_24->globalParams_0->H_0)[_S134 + int(3)]);
						*(&(kernelContext_24->globalParams_0->S_0)[sp_14 + int(1)]) = *(&(kernelContext_24->globalParams_0->H_0)[_S134 + int(2)]);

#line 480
						sp_15 = _S138;

#line 474
					} else {
#line 474
						sp_15 = sp_14;

#line 474
					}

#line 471
				}

#line 467
			}

#line 454
		}

#line 454
		sp_13 = sp_15;

#line 449
	}

#line 487
	return;
}

#line 489
static void key_args_0(int32_t args_0, int32_t n_3, int32_t s_6, KernelContext_0 *kernelContext_25) {
#line 490
	*(&(kernelContext_25->globalParams_0->R_0)[int(4)]) = int(0);
	*(&(kernelContext_25->globalParams_0->R_0)[int(5)]) = int(0);

#line 491
	int32_t i_6 = int(0);

	for (;;) {
#line 493
		if (i_6 < n_3) {
		} else {
#line 493
			break;
		}

#line 493
		key_term_0(*(&(kernelContext_25->globalParams_0->H_0)[args_0 + i_6]), s_6, kernelContext_25);

#line 493
		i_6 = i_6 + int(1);

#line 493
	}

	if ((*(&(kernelContext_25->globalParams_0->R_0)[int(5)])) > int(1024)) {
#line 497
		die_0(int(5), kernelContext_25);

#line 497
	}

	return;
}

#line 582
static int32_t qword_0(int32_t rel_0, int32_t j_0, KernelContext_0 *kernelContext_26) {
#line 583
	if (j_0 == int(0)) {
#line 584
		return rel_0;
	}
	if (j_0 == int(1)) {
#line 587
		return *(&(kernelContext_26->globalParams_0->R_0)[int(4)]);
	}
	return *(&(kernelContext_26->globalParams_0->K_0)[j_0 - int(2)]);
}

#line 602
static int32_t trie_get_0(int32_t t_5, int32_t w_0, KernelContext_0 *kernelContext_27) {
#line 603
	int32_t *_S139 = (&(kernelContext_27->globalParams_0->H_0)[t_5 + int(1)]);

#line 603
	int32_t l_0 = int(0);

#line 603
	int32_t a_5 = *_S139;

	for (;;) {
#line 605
		bool _S140;

#line 605
		if (l_0 < int(7)) {
#line 605
			_S140 = a_5 != int(0);

#line 605
		} else {
#line 605
			_S140 = false;

#line 605
		}

#line 605
		if (_S140) {
		} else {
#line 605
			break;
		}

		uint32_t _S141 = uint32_t(*(&(kernelContext_27->globalParams_0->H_0)[a_5]));

#line 608
		uint32_t _S142 = uint32_t(int32_t((uint32_t(w_0) >> uint32_t(int(5) * l_0)) & 31U));

#line 608
		if (((_S141 >> _S142) & 1U) == 0U) {
#line 609
			return int(0);
		}
		int32_t *_S143 = (&(kernelContext_27->globalParams_0->H_0)[a_5 + int(1) + int32_t((U32_countbits((_S141 & ((1U << _S142) - 1U)))))]);

#line 611
		l_0 = l_0 + int(1);

#line 611
		a_5 = *_S143;

#line 605
	}

#line 614
	return a_5;
}

#line 502
static int32_t key_eq_0(int32_t k_3, int32_t len_0, KernelContext_0 *kernelContext_28) {
#line 503
	if (len_0 != (*(&(kernelContext_28->globalParams_0->R_0)[int(4)]))) {
#line 504
		return int(0);
	}

#line 504
	int32_t i_7 = int(0);

	for (;;) {
#line 507
		if (i_7 < len_0) {
		} else {
#line 507
			break;
		}

#line 508
		if ((*(&(kernelContext_28->globalParams_0->H_0)[k_3 + i_7])) != (*(&(kernelContext_28->globalParams_0->K_0)[i_7]))) {
#line 509
			return int(0);
		}

#line 509
		i_7 = i_7 + int(1);

#line 507
	}

#line 513
	return int(1);
}

#line 656
static int32_t key_node_0(int32_t rel_1, KernelContext_0 *kernelContext_29) {
#line 656
	bool _S144;

#line 656
	bool _S145;
	if ((*(&(kernelContext_29->globalParams_0->R_0)[int(35)])) == int(0)) {
#line 658
		return int(0);
	}

#line 658
	int32_t t_6 = *(&(kernelContext_29->globalParams_0->R_0)[int(35)]);

#line 658
	int32_t j_1 = int(0);

	for (;;) {
#line 662
		bool _S146 = t_6 > int(0);

#line 662
		_S144 = _S146;

#line 662
		if (_S146) {
#line 662
			_S145 = j_1 < (*(&(kernelContext_29->globalParams_0->R_0)[int(4)]) + int(2));

#line 662
		} else {
#line 662
			_S145 = false;

#line 662
		}

#line 662
		if (_S145) {
		} else {
#line 662
			break;
		}

#line 662
		int32_t _S147 = qword_0(rel_1, j_1, kernelContext_29);

#line 662
		int32_t _S148 = trie_get_0(t_6, _S147, kernelContext_29);

		int32_t _S149 = j_1 + int(1);

#line 664
		t_6 = _S148;

#line 664
		j_1 = _S149;

#line 662
	}

	if (_S144) {
#line 666
		_S145 = true;

#line 666
	} else {
#line 666
		_S145 = t_6 == int(0);

#line 666
	}

#line 666
	if (_S145) {
#line 667
		return int(0);
	}
	int32_t e_1 = int(0) - t_6;
	if ((*(&(kernelContext_29->globalParams_0->H_0)[e_1])) == rel_1) {
#line 670
		int32_t _S150 = key_eq_0(*(&(kernelContext_29->globalParams_0->H_0)[e_1 + int(2)]), *(&(kernelContext_29->globalParams_0->H_0)[e_1 + int(3)]), kernelContext_29);

#line 670
		_S145 = _S150 == int(1);

#line 670
	} else {
#line 670
		_S145 = false;

#line 670
	}

#line 670
	if (_S145) {
#line 671
		return e_1;
	} else {
#line 673
		return int(0);
	}

#line 673
}

#line 723
static int32_t table_find_0(int32_t rel_2, int32_t args_1, int32_t n_4, int32_t s_7, KernelContext_0 *kernelContext_30) {
#line 723
	key_args_0(args_1, n_4, s_7, kernelContext_30);

	if ((*(&(kernelContext_30->globalParams_0->R_0)[int(3)])) == int(0)) {
#line 726
		*(&(kernelContext_30->globalParams_0->R_0)[int(35)]) = int(0);

#line 725
	}

#line 725
	int32_t _S151 = key_node_0(rel_2, kernelContext_30);

	return _S151;
}

#line 516
static int32_t key_copy_0(KernelContext_0 *kernelContext_31) {
#line 516
	int32_t _S152 = alloc_0(*(&(kernelContext_31->globalParams_0->R_0)[int(4)]) + int(1), kernelContext_31);

#line 516
	int32_t i_8 = int(0);

	for (;;) {
#line 519
		bool _S153;

#line 519
		if (i_8 < (*(&(kernelContext_31->globalParams_0->R_0)[int(4)]))) {
#line 519
			_S153 = (*(&(kernelContext_31->globalParams_0->R_0)[int(1)])) == int(0);

#line 519
		} else {
#line 519
			_S153 = false;

#line 519
		}

#line 519
		if (_S153) {
		} else {
#line 519
			break;
		}

#line 520
		*(&(kernelContext_31->globalParams_0->H_0)[_S152 + i_8]) = *(&(kernelContext_31->globalParams_0->K_0)[i_8]);

#line 520
		i_8 = i_8 + int(1);

#line 519
	}

	return _S152;
}

#line 649
static int32_t trie_node_0(KernelContext_0 *kernelContext_32) {
#line 649
	int32_t _S154 = alloc_0(int(2), kernelContext_32);

	*(&(kernelContext_32->globalParams_0->H_0)[_S154]) = int(0);
	*(&(kernelContext_32->globalParams_0->H_0)[_S154 + int(1)]) = int(0);
	return _S154;
}

#line 617
static int32_t trie_slot_0(int32_t t_7, int32_t w_1, KernelContext_0 *kernelContext_33) {
#line 618
	int32_t _S155 = t_7 + int(1);

#line 618
	int32_t l_1 = int(0);

#line 618
	int32_t slot_0 = _S155;

	for (;;) {
#line 620
		bool _S156;

#line 620
		if (l_1 < int(7)) {
#line 620
			_S156 = (*(&(kernelContext_33->globalParams_0->R_0)[int(1)])) == int(0);

#line 620
		} else {
#line 620
			_S156 = false;

#line 620
		}

#line 620
		if (_S156) {
		} else {
#line 620
			break;
		}

#line 621
		int32_t *_S157 = (&(kernelContext_33->globalParams_0->H_0)[slot_0]);

#line 621
		int32_t a_6 = *_S157;
		int32_t ix_0 = int32_t((uint32_t(w_1) >> uint32_t(int(5) * l_1)) & 31U);

#line 622
		int32_t bm_0;
		if ((*_S157) == int(0)) {
#line 623
			bm_0 = int(0);

#line 623
		} else {
#line 623
			bm_0 = *(&(kernelContext_33->globalParams_0->H_0)[a_6]);

#line 623
		}
		uint32_t _S158 = uint32_t(bm_0);

#line 624
		uint32_t _S159 = uint32_t(ix_0);

#line 624
		uint32_t _S160 = 1U << _S159;

#line 624
		int32_t pos_0 = int32_t((U32_countbits((_S158 & (_S160 - 1U)))));

#line 624
		bool _S161;
		if (a_6 != int(0)) {
#line 625
			_S161 = ((_S158 >> _S159) & 1U) != 0U;

#line 625
		} else {
#line 625
			_S161 = false;

#line 625
		}

#line 625
		if (_S161) {
#line 625
			slot_0 = a_6 + int(1) + pos_0;

#line 625
		} else {
			int32_t n_5 = int32_t((U32_countbits((_S158))));

#line 628
			int32_t _S162 = alloc_0(n_5 + int(2), kernelContext_33);

			*(&(kernelContext_33->globalParams_0->H_0)[_S162]) = int32_t(_S158 | _S160);

#line 630
			int32_t i_9 = int(0);

			for (;;) {
#line 632
				bool _S163;

#line 632
				if (i_9 < pos_0) {
#line 632
					_S163 = (*(&(kernelContext_33->globalParams_0->R_0)[int(1)])) == int(0);

#line 632
				} else {
#line 632
					_S163 = false;

#line 632
				}

#line 632
				if (_S163) {
				} else {
#line 632
					break;
				}

#line 633
				*(&(kernelContext_33->globalParams_0->H_0)[_S162 + int(1) + i_9]) = *(&(kernelContext_33->globalParams_0->H_0)[a_6 + int(1) + i_9]);

#line 633
				i_9 = i_9 + int(1);

#line 632
			}

			int32_t _S164 = _S162 + int(1) + pos_0;

#line 636
			*(&(kernelContext_33->globalParams_0->H_0)[_S164]) = int(0);

#line 636
			int32_t i_10 = i_9;
			for (;;) {
#line 637
				bool _S165;

#line 637
				if (i_10 < n_5) {
#line 637
					_S165 = (*(&(kernelContext_33->globalParams_0->R_0)[int(1)])) == int(0);

#line 637
				} else {
#line 637
					_S165 = false;

#line 637
				}

#line 637
				if (_S165) {
				} else {
#line 637
					break;
				}

#line 638
				*(&(kernelContext_33->globalParams_0->H_0)[_S162 + int(2) + i_10]) = *(&(kernelContext_33->globalParams_0->H_0)[a_6 + int(1) + i_10]);

#line 638
				i_10 = i_10 + int(1);

#line 637
			}

			*(&(kernelContext_33->globalParams_0->H_0)[slot_0]) = _S162;

#line 641
			slot_0 = _S164;

#line 625
		}

#line 625
		l_1 = l_1 + int(1);

#line 620
	}

#line 646
	return slot_0;
}

#line 592
static int32_t eword_0(int32_t e_2, int32_t j_2, KernelContext_0 *kernelContext_34) {
#line 593
	if (j_2 == int(0)) {
#line 594
		return *(&(kernelContext_34->globalParams_0->H_0)[e_2]);
	}
	if (j_2 == int(1)) {
#line 597
		return *(&(kernelContext_34->globalParams_0->H_0)[e_2 + int(3)]);
	}
	return *(&(kernelContext_34->globalParams_0->H_0)[*(&(kernelContext_34->globalParams_0->H_0)[e_2 + int(2)]) + j_2 - int(2)]);
}

#line 677
static void key_put_0(int32_t rel_3, int32_t e_3, KernelContext_0 *kernelContext_35) {
#line 678
	if ((*(&(kernelContext_35->globalParams_0->R_0)[int(35)])) == int(0)) {
#line 679
		int32_t *_S166 = (&(kernelContext_35->globalParams_0->R_0)[int(35)]);

#line 679
		int32_t _S167 = trie_node_0(kernelContext_35);

#line 679
		*_S166 = _S167;

#line 678
	}

	int32_t *_S168 = (&(kernelContext_35->globalParams_0->R_0)[int(35)]);

#line 681
	int32_t go_2 = int(1);

#line 681
	int32_t t_8 = *_S168;

#line 681
	int32_t j_3 = int(0);

	for (;;) {
#line 684
		bool _S169;

#line 684
		if (go_2 == int(1)) {
#line 684
			_S169 = (*(&(kernelContext_35->globalParams_0->R_0)[int(1)])) == int(0);

#line 684
		} else {
#line 684
			_S169 = false;

#line 684
		}

#line 684
		if (_S169) {
		} else {
#line 684
			break;
		}

#line 684
		int32_t _S170 = qword_0(rel_3, j_3, kernelContext_35);

#line 684
		int32_t _S171 = trie_slot_0(t_8, _S170, kernelContext_35);

		int32_t *_S172 = (&(kernelContext_35->globalParams_0->H_0)[_S171]);

#line 686
		int32_t ch_0 = *_S172;

#line 686
		int32_t go_3;

#line 686
		int32_t j_4;

#line 686
		int32_t t_9;
		if ((*_S172) == int(0)) {
#line 688
			*(&(kernelContext_35->globalParams_0->H_0)[_S171]) = int(0) - e_3;

#line 688
			go_3 = int(0);

#line 688
			t_9 = t_8;

#line 688
			j_4 = j_3;

#line 687
		} else {
			if (ch_0 > int(0)) {
				int32_t _S173 = j_3 + int(1);

#line 693
				go_3 = go_2;

#line 693
				t_9 = ch_0;

#line 693
				j_4 = _S173;

#line 691
			} else {
				int32_t _S174 = int(0) - ch_0;
				int32_t _S175 = j_3 + int(1);

#line 696
				int32_t _S176 = trie_node_0(kernelContext_35);

				*(&(kernelContext_35->globalParams_0->H_0)[_S171]) = _S176;

#line 698
				go_3 = go_2;

#line 698
				j_4 = _S175;

#line 698
				t_9 = _S176;

				for (;;) {
#line 700
					bool _S177;

#line 700
					if (go_3 == int(1)) {
#line 700
						_S177 = (*(&(kernelContext_35->globalParams_0->R_0)[int(1)])) == int(0);

#line 700
					} else {
#line 700
						_S177 = false;

#line 700
					}

#line 700
					if (_S177) {
					} else {
#line 700
						break;
					}

#line 700
					int32_t _S178 = qword_0(rel_3, j_4, kernelContext_35);

#line 700
					int32_t _S179 = eword_0(_S174, j_4, kernelContext_35);

					if (_S178 == _S179) {
#line 703
						int32_t _S180 = trie_slot_0(t_9, _S178, kernelContext_35);

#line 703
						int32_t _S181 = trie_node_0(kernelContext_35);

						*(&(kernelContext_35->globalParams_0->H_0)[_S180]) = _S181;

#line 706
						j_4 = j_4 + int(1);

#line 706
						t_9 = _S181;

#line 703
					} else {
#line 703
						int32_t _S182 = trie_slot_0(t_9, _S179, kernelContext_35);

#line 711
						*(&(kernelContext_35->globalParams_0->H_0)[_S182]) = int(0) - _S174;

#line 711
						int32_t _S183 = trie_slot_0(t_9, _S178, kernelContext_35);

						*(&(kernelContext_35->globalParams_0->H_0)[_S183]) = int(0) - e_3;

#line 713
						go_3 = int(0);

#line 703
					}

#line 700
				}

#line 691
			}

#line 687
		}

#line 687
		go_2 = go_3;

#line 687
		t_8 = t_9;

#line 687
		j_3 = j_4;

#line 684
	}

#line 720
	return;
}

#line 397
static int32_t unit_0(int32_t st_2, KernelContext_0 *kernelContext_36) {
#line 397
	int32_t _S184 = sn_0(int(2), kernelContext_36);

	*(&(kernelContext_36->globalParams_0->H_0)[_S184 + int(1)]) = st_2;
	*(&(kernelContext_36->globalParams_0->H_0)[_S184 + int(2)]) = int(24);
	return _S184;
}

#line 431
static int32_t with_sub_0(int32_t st_3, int32_t sub_0, KernelContext_0 *kernelContext_37) {
#line 431
	int32_t _S185 = dup_state_0(st_3, kernelContext_37);

	*(&(kernelContext_37->globalParams_0->H_0)[_S185]) = sub_0;
	return _S185;
}

#line 411
static int32_t bind_0(int32_t a_7, int32_t g_0, int32_t f_1, KernelContext_0 *kernelContext_38) {
#line 411
	int32_t _S186 = sn_0(int(5), kernelContext_38);

	*(&(kernelContext_38->globalParams_0->H_0)[_S186 + int(2)]) = a_7;
	*(&(kernelContext_38->globalParams_0->H_0)[_S186 + int(4)]) = g_0;
	*(&(kernelContext_38->globalParams_0->H_0)[_S186 + int(5)]) = f_1;
	return _S186;
}

#line 404
static int32_t mplus_0(int32_t a_8, int32_t b_2, KernelContext_0 *kernelContext_39) {
#line 404
	int32_t _S187 = sn_0(int(4), kernelContext_39);

	*(&(kernelContext_39->globalParams_0->H_0)[_S187 + int(2)]) = a_8;
	*(&(kernelContext_39->globalParams_0->H_0)[_S187 + int(3)]) = b_2;
	return _S187;
}

#line 889
static int32_t eval_0(int32_t pc0_0, int32_t frame_1, int32_t st_4, KernelContext_0 *kernelContext_40) {
#line 889
	bool _S188;

	int32_t pc_3 = pc0_0;

#line 891
	int32_t mode_0 = int(0);

#line 891
	int32_t sp_16 = int(0);

#line 891
	int32_t res_0 = int(24);

	for (;;) {
#line 894
		if ((*(&(kernelContext_40->globalParams_0->R_0)[int(1)])) == int(0)) {
		} else {
#line 894
			break;
		}

#line 894
		int32_t mode_1;

#line 894
		int32_t sp_17;

#line 894
		int32_t res_1;
		if (mode_0 == int(0)) {
#line 896
			if ((*(&(kernelContext_40->globalParams_0->R_0)[int(2)])) == int(0)) {
#line 896
				die_0(int(2), kernelContext_40);

				return int(24);
			}
			*(&(kernelContext_40->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_40->globalParams_0->R_0)[int(2)]) - int(1);
			int32_t *_S189 = (&(kernelContext_40->globalParams_0->W_0)[pc_3]);

#line 901
			int32_t op_1 = *_S189;
			pc_3 = pc_3 + int(1);

			if ((*_S189) == int(1)) {
#line 905
				int32_t _S190 = unit_0(st_4, kernelContext_40);

#line 905
				mode_1 = int(1);

#line 905
				sp_17 = sp_16;

#line 905
				res_1 = _S190;

#line 905
			} else {
				if (op_1 == int(2)) {
#line 908
					mode_1 = int(1);

#line 908
					sp_17 = sp_16;

#line 908
					res_1 = int(24);

#line 908
				} else {
					bool _S191 = op_1 == int(3);

#line 911
					bool _S192;

#line 911
					if (_S191) {
#line 911
						_S192 = true;

#line 911
					} else {
#line 911
						_S192 = op_1 == int(4);

#line 911
					}

#line 911
					if (_S192) {
#line 911
						int32_t _S193 = inst_0(&pc_3, frame_1, kernelContext_40);

#line 911
						int32_t _S194 = inst_0(&pc_3, frame_1, kernelContext_40);

						int32_t sub_1 = *(&(kernelContext_40->globalParams_0->H_0)[st_4]);

#line 914
						int32_t _S195 = unify_0(_S193, _S194, &sub_1, kernelContext_40);

						if (_S191) {
#line 917
							if (_S195 == int(1)) {
#line 917
								int32_t _S196 = with_sub_0(st_4, sub_1, kernelContext_40);

#line 917
								int32_t _S197 = unit_0(_S196, kernelContext_40);

#line 917
								res_1 = _S197;

#line 917
							} else {
#line 917
								res_1 = int(24);

#line 917
							}

#line 916
						} else {
#line 923
							if (_S195 == int(1)) {
#line 923
								res_1 = int(24);

#line 923
							} else {
#line 923
								int32_t _S198 = unit_0(st_4, kernelContext_40);

#line 923
								res_1 = _S198;

#line 923
							}

#line 916
						}

#line 916
						mode_1 = int(1);

#line 916
						sp_17 = sp_16;

#line 911
					} else {
#line 911
						bool _S199;

#line 930
						if (op_1 == int(5)) {
#line 930
							_S199 = true;

#line 930
						} else {
#line 930
							_S199 = op_1 == int(6);

#line 930
						}

#line 930
						if (_S199) {
#line 931
							int32_t _S200 = sp_16 + int(2);

#line 931
							if (_S200 > (*(&(kernelContext_40->globalParams_0->R_0)[int(18)]))) {
#line 931
								die_0(int(1), kernelContext_40);

								return int(24);
							}
							*(&(kernelContext_40->globalParams_0->EV_0)[sp_16]) = op_1;
							*(&(kernelContext_40->globalParams_0->EV_0)[sp_16 + int(1)]) = pc_3 + int(1) + *(&(kernelContext_40->globalParams_0->W_0)[pc_3]);

							pc_3 = pc_3 + int(1);

#line 938
							mode_1 = int(0);

#line 938
							sp_17 = _S200;

#line 938
							res_1 = int(24);

#line 930
						} else {
#line 930
							bool _S201;

#line 941
							if (op_1 == int(7)) {
#line 942
								int32_t r_4 = *(&(kernelContext_40->globalParams_0->W_0)[pc_3]);
								int32_t *_S202 = (&(kernelContext_40->globalParams_0->W_0)[pc_3 + int(1)]);

#line 943
								int32_t n_6 = *_S202;
								pc_3 = pc_3 + int(2);

#line 944
								int32_t _S203 = alloc_0(*_S202 + int(1), kernelContext_40);

#line 944
								mode_1 = int(0);

								for (;;) {
#line 947
									if (mode_1 < n_6) {
#line 947
										_S201 = (*(&(kernelContext_40->globalParams_0->R_0)[int(1)])) == int(0);

#line 947
									} else {
#line 947
										_S201 = false;

#line 947
									}

#line 947
									if (_S201) {
									} else {
#line 947
										break;
									}

#line 947
									int32_t _S204 = inst_0(&pc_3, frame_1, kernelContext_40);

									*(&(kernelContext_40->globalParams_0->H_0)[_S203 + mode_1]) = _S204;

#line 949
									mode_1 = mode_1 + int(1);

#line 947
								}

#line 947
								int32_t _S205 = sn_0(int(6), kernelContext_40);

#line 953
								*(&(kernelContext_40->globalParams_0->H_0)[_S205 + int(4)]) = r_4;
								*(&(kernelContext_40->globalParams_0->H_0)[_S205 + int(5)]) = _S203;
								*(&(kernelContext_40->globalParams_0->H_0)[_S205 + int(1)]) = st_4;

#line 955
								int32_t _S206 = imm_0(_S205, kernelContext_40);

#line 955
								res_1 = _S206;

#line 941
							} else {
#line 958
								if (op_1 == int(8)) {
#line 959
									int32_t aop_2 = *(&(kernelContext_40->globalParams_0->W_0)[pc_3]);
									pc_3 = pc_3 + int(1);

#line 960
									int32_t _S207 = inst_0(&pc_3, frame_1, kernelContext_40);

#line 960
									int32_t _S208 = walk_0(_S207, *(&(kernelContext_40->globalParams_0->H_0)[st_4]), kernelContext_40);

#line 960
									int32_t _S209 = inst_0(&pc_3, frame_1, kernelContext_40);

#line 960
									int32_t _S210 = walk_0(_S209, *(&(kernelContext_40->globalParams_0->H_0)[st_4]), kernelContext_40);

#line 960
									int32_t _S211 = inst_0(&pc_3, frame_1, kernelContext_40);

#line 960
									int32_t _S212 = arith_0(aop_2, _S208, _S210, kernelContext_40);

#line 965
									if (_S212 != int(0)) {
#line 966
										int32_t sub_2 = *(&(kernelContext_40->globalParams_0->H_0)[st_4]);

#line 966
										int32_t _S213 = unify_0(_S211, _S212, &sub_2, kernelContext_40);

										if (_S213 == int(1)) {
#line 968
											int32_t _S214 = with_sub_0(st_4, sub_2, kernelContext_40);

#line 968
											int32_t _S215 = unit_0(_S214, kernelContext_40);

#line 968
											res_1 = _S215;

#line 968
										} else {
#line 968
											res_1 = int(24);

#line 968
										}

#line 965
									} else {
#line 965
										res_1 = int(24);

#line 965
									}

#line 958
								} else {
#line 975
									if (op_1 == int(9)) {
#line 975
										int32_t _S216 = alloc_0(int(4), kernelContext_40);

										*(&(kernelContext_40->globalParams_0->H_0)[_S216]) = *(&(kernelContext_40->globalParams_0->W_0)[pc_3]);
										int32_t _S217 = _S216 + int(1);

#line 978
										*(&(kernelContext_40->globalParams_0->H_0)[_S217]) = *(&(kernelContext_40->globalParams_0->W_0)[pc_3 + int(1)]);
										pc_3 = pc_3 + int(2);
										int32_t *_S218 = (&(kernelContext_40->globalParams_0->H_0)[_S217]);

#line 980
										int32_t n_7 = *_S218;

#line 980
										int32_t _S219 = alloc_0(*_S218 + int(1), kernelContext_40);

										*(&(kernelContext_40->globalParams_0->H_0)[_S216 + int(2)]) = _S219;

#line 982
										mode_1 = int(0);

										for (;;) {
#line 984
											if (mode_1 < n_7) {
#line 984
												_S201 = (*(&(kernelContext_40->globalParams_0->R_0)[int(1)])) == int(0);

#line 984
											} else {
#line 984
												_S201 = false;

#line 984
											}

#line 984
											if (_S201) {
											} else {
#line 984
												break;
											}

#line 984
											int32_t _S220 = inst_0(&pc_3, frame_1, kernelContext_40);

											*(&(kernelContext_40->globalParams_0->H_0)[_S219 + mode_1]) = _S220;

#line 986
											mode_1 = mode_1 + int(1);

#line 984
										}

#line 989
										*(&(kernelContext_40->globalParams_0->H_0)[_S216 + int(3)]) = *(&(kernelContext_40->globalParams_0->H_0)[st_4 + int(3)]);

#line 989
										int32_t _S221 = dup_state_0(st_4, kernelContext_40);

										*(&(kernelContext_40->globalParams_0->H_0)[_S221 + int(3)]) = _S216;

#line 991
										int32_t _S222 = unit_0(_S221, kernelContext_40);

#line 991
										res_1 = _S222;

#line 975
									} else {
#line 994
										if (op_1 == int(10)) {
#line 994
											int32_t _S223 = alloc_0(int(3), kernelContext_40);

											*(&(kernelContext_40->globalParams_0->H_0)[_S223]) = *(&(kernelContext_40->globalParams_0->W_0)[pc_3]);
											pc_3 = pc_3 + int(1);

#line 997
											int32_t _S224 = inst_0(&pc_3, frame_1, kernelContext_40);

											int32_t *_S225 = (&(kernelContext_40->globalParams_0->H_0)[_S223 + int(1)]);

#line 999
											int32_t _S226 = walk_0(_S224, *(&(kernelContext_40->globalParams_0->H_0)[st_4]), kernelContext_40);

#line 999
											*_S225 = _S226;
											*(&(kernelContext_40->globalParams_0->H_0)[_S223 + int(2)]) = *(&(kernelContext_40->globalParams_0->H_0)[st_4 + int(2)]);

#line 1000
											int32_t _S227 = dup_state_0(st_4, kernelContext_40);

											*(&(kernelContext_40->globalParams_0->H_0)[_S227 + int(2)]) = _S223;

#line 1002
											int32_t _S228 = unit_0(_S227, kernelContext_40);

#line 1002
											res_1 = _S228;

#line 994
										} else {
#line 1005
											if (op_1 == int(11)) {
#line 1006
												int32_t _S229 = *(&(kernelContext_40->globalParams_0->W_0)[pc_3]);
												pc_3 = pc_3 + int(1);

#line 1007
												int32_t _S230 = inst_0(&pc_3, frame_1, kernelContext_40);

#line 1007
												mode_1 = *(&(kernelContext_40->globalParams_0->H_0)[st_4 + int(2)]);

												for (;;) {
#line 1010
													bool _S231 = mode_1 != int(0);

#line 1010
													_S188 = _S231;

#line 1010
													if (_S231) {
#line 1010
														_S201 = (*(&(kernelContext_40->globalParams_0->H_0)[mode_1])) != _S229;

#line 1010
													} else {
#line 1010
														_S201 = false;

#line 1010
													}

#line 1010
													if (_S201) {
													} else {
#line 1010
														break;
													}

#line 1010
													mode_1 = *(&(kernelContext_40->globalParams_0->H_0)[mode_1 + int(2)]);

#line 1010
												}

												if (_S188) {
#line 1014
													sp_17 = *(&(kernelContext_40->globalParams_0->H_0)[mode_1 + int(1)]);

#line 1014
												} else {
#line 1014
													sp_17 = int(16);

#line 1014
												}

												int32_t sub_3 = *(&(kernelContext_40->globalParams_0->H_0)[st_4]);

#line 1017
												int32_t _S232 = unify_0(_S230, sp_17, &sub_3, kernelContext_40);

												if (_S232 == int(1)) {
#line 1019
													int32_t _S233 = with_sub_0(st_4, sub_3, kernelContext_40);

#line 1019
													int32_t _S234 = unit_0(_S233, kernelContext_40);

#line 1019
													res_1 = _S234;

#line 1019
												} else {
#line 1019
													res_1 = int(24);

#line 1019
												}

#line 1005
											} else {
#line 1005
												die_0(int(3), kernelContext_40);

#line 1026
												return int(24);
											}

#line 994
										}

#line 975
									}

#line 958
								}

#line 941
							}

#line 941
							mode_1 = int(1);

#line 941
							sp_17 = sp_16;

#line 930
						}

#line 911
					}

#line 908
				}

#line 905
			}

#line 895
		} else {
#line 1037
			if (sp_16 == int(0)) {
#line 1038
				return res_0;
			}
			int32_t sp_18 = sp_16 - int(2);
			int32_t *_S235 = (&(kernelContext_40->globalParams_0->EV_0)[sp_18]);

#line 1041
			int32_t fk_0 = *_S235;
			int32_t _S236 = sp_18 + int(1);

#line 1042
			int32_t fv_0 = *(&(kernelContext_40->globalParams_0->EV_0)[_S236]);
			if ((*_S235) == int(5)) {
#line 1043
				int32_t _S237 = bind_0(res_0, fv_0, frame_1, kernelContext_40);

#line 1043
				mode_1 = mode_0;

#line 1043
				sp_17 = sp_18;

#line 1043
				res_1 = _S237;

#line 1043
			} else {
				if (fk_0 == int(6)) {
#line 1047
					*(&(kernelContext_40->globalParams_0->EV_0)[sp_18]) = int(7);
					*(&(kernelContext_40->globalParams_0->EV_0)[_S236]) = res_0;
					int32_t _S238 = sp_18 + int(2);
					pc_3 = fv_0;

#line 1050
					mode_1 = int(0);

#line 1050
					sp_17 = _S238;

#line 1050
					res_1 = res_0;

#line 1046
				} else {
#line 1046
					int32_t _S239 = mplus_0(fv_0, res_0, kernelContext_40);

#line 1046
					mode_1 = mode_0;

#line 1046
					sp_17 = sp_18;

#line 1046
					res_1 = _S239;

#line 1046
				}

#line 1043
			}

#line 895
		}

#line 895
		mode_0 = mode_1;

#line 895
		sp_16 = sp_17;

#line 895
		res_0 = res_1;

#line 894
	}

#line 1058
	return int(24);
}

#line 744
static int32_t wait_resume_0(int32_t w_2, KernelContext_0 *kernelContext_41) {
#line 745
	int32_t _S240 = *(&(kernelContext_41->globalParams_0->H_0)[w_2 + int(9)]);
	int32_t _S241 = *(&(kernelContext_41->globalParams_0->H_0)[w_2 + int(8)]);

#line 746
	int32_t i_11 = int(0);

	for (;;) {
#line 748
		if (i_11 < _S240) {
		} else {
#line 748
			break;
		}

#line 749
		int32_t *_S242 = (&(kernelContext_41->globalParams_0->H_0)[_S241 + i_11]);

#line 749
		int32_t x_5 = *_S242;
		if ((*(&(kernelContext_41->globalParams_0->H_0)[*(&(kernelContext_41->globalParams_0->H_0)[*_S242]) + int(7)])) != (*(&(kernelContext_41->globalParams_0->H_0)[*_S242 + int(1)]))) {
#line 751
			if (_S240 == int(1)) {
#line 752
				return *(&(kernelContext_41->globalParams_0->H_0)[x_5 + int(2)]);
			}

#line 752
			int32_t _S243 = sn_0(int(7), kernelContext_41);

#line 752
			int32_t _S244 = alloc_0(_S240, kernelContext_41);

			*(&(kernelContext_41->globalParams_0->H_0)[_S243 + int(8)]) = _S244;

#line 756
			int32_t j_5 = int(0);

#line 756
			int32_t cnt_0 = int(0);

			for (;;) {
#line 759
				bool _S245;

#line 759
				if (j_5 < _S240) {
#line 759
					_S245 = (*(&(kernelContext_41->globalParams_0->R_0)[int(1)])) == int(0);

#line 759
				} else {
#line 759
					_S245 = false;

#line 759
				}

#line 759
				if (_S245) {
				} else {
#line 759
					break;
				}

#line 760
				if (j_5 != i_11) {
#line 761
					*(&(kernelContext_41->globalParams_0->H_0)[_S244 + cnt_0]) = *(&(kernelContext_41->globalParams_0->H_0)[_S241 + j_5]);

#line 761
					cnt_0 = cnt_0 + int(1);

#line 760
				}

#line 760
				j_5 = j_5 + int(1);

#line 759
			}

#line 766
			*(&(kernelContext_41->globalParams_0->H_0)[_S243 + int(9)]) = cnt_0;

#line 766
			int32_t _S246 = mplus_0(*(&(kernelContext_41->globalParams_0->H_0)[x_5 + int(2)]), _S243, kernelContext_41);
			return _S246;
		}

#line 767
		i_11 = i_11 + int(1);

#line 748
	}

#line 771
	return int(0);
}

static int32_t wait_merge_0(int32_t a_9, int32_t b_3, KernelContext_0 *kernelContext_42) {
#line 774
	bool _S247;

#line 774
	int32_t _S248 = sn_0(int(7), kernelContext_42);

	int32_t *_S249 = (&(kernelContext_42->globalParams_0->H_0)[a_9 + int(9)]);

#line 776
	int32_t na_0 = *_S249;
	int32_t *_S250 = (&(kernelContext_42->globalParams_0->H_0)[b_3 + int(9)]);

#line 777
	int32_t nb_0 = *_S250;
	int32_t _S251 = *_S249 + *_S250;

#line 778
	int32_t _S252 = alloc_0(_S251, kernelContext_42);
	*(&(kernelContext_42->globalParams_0->H_0)[_S248 + int(8)]) = _S252;
	*(&(kernelContext_42->globalParams_0->H_0)[_S248 + int(9)]) = _S251;

#line 780
	int32_t i_12 = int(0);

	for (;;) {
#line 782
		if (i_12 < na_0) {
#line 782
			_S247 = (*(&(kernelContext_42->globalParams_0->R_0)[int(1)])) == int(0);

#line 782
		} else {
#line 782
			_S247 = false;

#line 782
		}

#line 782
		if (_S247) {
		} else {
#line 782
			break;
		}

#line 783
		*(&(kernelContext_42->globalParams_0->H_0)[_S252 + i_12]) = *(&(kernelContext_42->globalParams_0->H_0)[*(&(kernelContext_42->globalParams_0->H_0)[a_9 + int(8)]) + i_12]);

#line 783
		i_12 = i_12 + int(1);

#line 782
	}

#line 782
	i_12 = int(0);

#line 787
	for (;;) {
#line 787
		if (i_12 < nb_0) {
#line 787
			_S247 = (*(&(kernelContext_42->globalParams_0->R_0)[int(1)])) == int(0);

#line 787
		} else {
#line 787
			_S247 = false;

#line 787
		}

#line 787
		if (_S247) {
		} else {
#line 787
			break;
		}

#line 788
		*(&(kernelContext_42->globalParams_0->H_0)[_S252 + na_0 + i_12]) = *(&(kernelContext_42->globalParams_0->H_0)[*(&(kernelContext_42->globalParams_0->H_0)[b_3 + int(8)]) + i_12]);

#line 788
		i_12 = i_12 + int(1);

#line 787
	}

	return _S248;
}

static int32_t wait_map_0(int32_t w_3, int32_t kind_2, int32_t goal_0, int32_t frame_2, int32_t entry_0, KernelContext_0 *kernelContext_43) {
#line 794
	int32_t _S253 = sn_0(int(7), kernelContext_43);

	int32_t *_S254 = (&(kernelContext_43->globalParams_0->H_0)[w_3 + int(9)]);

#line 796
	int32_t nw_0 = *_S254;

#line 796
	int32_t _S255 = alloc_0(*_S254, kernelContext_43);

	*(&(kernelContext_43->globalParams_0->H_0)[_S253 + int(8)]) = _S255;
	*(&(kernelContext_43->globalParams_0->H_0)[_S253 + int(9)]) = nw_0;

#line 799
	int32_t i_13 = int(0);

	for (;;) {
#line 801
		bool _S256;

#line 801
		if (i_13 < nw_0) {
#line 801
			_S256 = (*(&(kernelContext_43->globalParams_0->R_0)[int(1)])) == int(0);

#line 801
		} else {
#line 801
			_S256 = false;

#line 801
		}

#line 801
		if (_S256) {
		} else {
#line 801
			break;
		}

#line 801
		int32_t _S257 = alloc_0(int(3), kernelContext_43);

#line 801
		cp_0(_S257, *(&(kernelContext_43->globalParams_0->H_0)[*(&(kernelContext_43->globalParams_0->H_0)[w_3 + int(8)]) + i_13]), int(3), kernelContext_43);

#line 801
		int32_t _S258 = sn_0(kind_2, kernelContext_43);

		int32_t _S259 = _S257 + int(2);

#line 805
		*(&(kernelContext_43->globalParams_0->H_0)[_S258 + int(2)]) = *(&(kernelContext_43->globalParams_0->H_0)[_S259]);
		*(&(kernelContext_43->globalParams_0->H_0)[_S258 + int(4)]) = goal_0;
		*(&(kernelContext_43->globalParams_0->H_0)[_S258 + int(5)]) = frame_2;
		*(&(kernelContext_43->globalParams_0->H_0)[_S258 + int(6)]) = entry_0;
		*(&(kernelContext_43->globalParams_0->H_0)[_S259]) = _S258;
		*(&(kernelContext_43->globalParams_0->H_0)[_S255 + i_13]) = _S257;

#line 810
		i_13 = i_13 + int(1);

#line 801
	}

#line 813
	return _S253;
}

#line 1061
static int32_t whnf_0(int32_t s0_1, KernelContext_0 *kernelContext_44) {
#line 1061
	bool _S260;

#line 1061
	int32_t _S261;

#line 1061
	int32_t mode_2 = int(0);

#line 1061
	int32_t cur_0 = s0_1;

#line 1061
	int32_t sp_19 = int(0);

#line 1061
	int32_t res_2 = int(24);

#line 1066
	for (;;) {
#line 1066
		if ((*(&(kernelContext_44->globalParams_0->R_0)[int(1)])) == int(0)) {
		} else {
#line 1066
			break;
		}

#line 1066
		int32_t sp_20;

#line 1066
		int32_t kk_0;

#line 1066
		int32_t mode_3;

#line 1066
		int32_t cur_1;

#line 1066
		int32_t res_3;

#line 1066
		bool _S262;

#line 1066
		bool _S263;

#line 1066
		bool _S264;
		if (mode_2 == int(0)) {
#line 1068
			if ((*(&(kernelContext_44->globalParams_0->R_0)[int(2)])) == int(0)) {
#line 1068
				die_0(int(2), kernelContext_44);

				return int(24);
			}
			*(&(kernelContext_44->globalParams_0->R_0)[int(2)]) = *(&(kernelContext_44->globalParams_0->R_0)[int(2)]) - int(1);
			int32_t *_S265 = (&(kernelContext_44->globalParams_0->H_0)[cur_0]);

#line 1073
			int32_t k_4 = *_S265;
			if ((*_S265) == int(1)) {
#line 1074
				_S262 = true;

#line 1074
			} else {
#line 1074
				_S262 = k_4 == int(2);

#line 1074
			}

#line 1074
			if (_S262) {
#line 1074
				_S263 = true;

#line 1074
			} else {
#line 1074
				if (k_4 == int(3)) {
#line 1074
					_S263 = true;

#line 1074
				} else {
#line 1074
					_S263 = k_4 == int(7);

#line 1074
				}

#line 1074
			}

#line 1074
			if (_S263) {
#line 1074
				mode_3 = int(1);

#line 1074
				cur_1 = cur_0;

#line 1074
				sp_20 = sp_19;

#line 1074
				res_3 = cur_0;

#line 1074
			} else {
				if (k_4 == int(4)) {
#line 1078
					_S264 = true;

#line 1078
				} else {
#line 1078
					_S264 = k_4 == int(5);

#line 1078
				}

#line 1078
				bool _S266;

#line 1078
				if (_S264) {
#line 1078
					_S266 = true;

#line 1078
				} else {
#line 1078
					_S266 = k_4 == int(9);

#line 1078
				}

#line 1078
				if (_S266) {
#line 1079
					int32_t _S267 = sp_19 + int(3);

#line 1079
					if (_S267 > (*(&(kernelContext_44->globalParams_0->R_0)[int(17)]))) {
#line 1079
						die_0(int(1), kernelContext_44);

						return int(24);
					}
					*(&(kernelContext_44->globalParams_0->C_0)[sp_19]) = k_4;
					*(&(kernelContext_44->globalParams_0->C_0)[sp_19 + int(1)]) = cur_0;
					*(&(kernelContext_44->globalParams_0->C_0)[sp_19 + int(2)]) = int(0);

					int32_t *_S268 = (&(kernelContext_44->globalParams_0->H_0)[cur_0 + int(2)]);

#line 1087
					mode_3 = mode_2;

#line 1087
					cur_1 = *_S268;

#line 1087
					sp_20 = _S267;

#line 1087
					res_3 = res_2;

#line 1078
				} else {
#line 1078
					bool _S269;

#line 1089
					if (k_4 == int(8)) {
#line 1090
						int32_t *_S270 = (&(kernelContext_44->globalParams_0->H_0)[cur_0 + int(6)]);

#line 1090
						int32_t e_4 = *_S270;
						int32_t _S271 = *(&(kernelContext_44->globalParams_0->H_0)[*_S270 + int(1)]);

						int32_t _S272 = cur_0 + int(3);

#line 1093
						if ((*(&(kernelContext_44->globalParams_0->H_0)[_S272])) < int(0)) {
#line 1094
							*(&(kernelContext_44->globalParams_0->H_0)[_S272]) = *(&(kernelContext_44->globalParams_0->H_0)[e_4 + int(7)]);

#line 1093
						}

#line 1093
						sp_20 = int(0);

#line 1093
						mode_3 = mode_2;

#line 1093
						res_3 = res_2;

						for (;;) {
#line 1096
							bool _S273 = sp_20 == int(0);

#line 1096
							_S260 = _S273;

#line 1096
							if (_S273) {
#line 1096
								_S269 = (*(&(kernelContext_44->globalParams_0->H_0)[cur_0 + int(7)])) < (*(&(kernelContext_44->globalParams_0->H_0)[_S272]));

#line 1096
							} else {
#line 1096
								_S269 = false;

#line 1096
							}

#line 1096
							bool _S274;

#line 1096
							if (_S269) {
#line 1096
								_S274 = (*(&(kernelContext_44->globalParams_0->R_0)[int(1)])) == int(0);

#line 1096
							} else {
#line 1096
								_S274 = false;

#line 1096
							}

#line 1096
							if (_S274) {
							} else {
#line 1096
								break;
							}

#line 1097
							int32_t _S275 = cur_0 + int(7);

#line 1097
							int32_t *_S276 = (&(kernelContext_44->globalParams_0->H_0)[_S275]);

#line 1097
							int32_t i_14 = *_S276;
							*(&(kernelContext_44->globalParams_0->H_0)[_S275]) = *_S276 + int(1);

#line 1098
							int32_t _S277 = dup_state_0(*(&(kernelContext_44->globalParams_0->H_0)[cur_0 + int(1)]), kernelContext_44);

							*(&(kernelContext_44->globalParams_0->R_0)[int(6)]) = int(0);
							int32_t sub_4 = *(&(kernelContext_44->globalParams_0->H_0)[_S277]);

#line 1101
							kk_0 = int(0);

#line 1101
							cur_1 = int(1);

							for (;;) {
#line 1104
								bool _S278;

#line 1104
								if (kk_0 < _S271) {
#line 1104
									_S278 = cur_1 == int(1);

#line 1104
								} else {
#line 1104
									_S278 = false;

#line 1104
								}

#line 1104
								if (_S278) {
								} else {
#line 1104
									break;
								}

#line 1104
								int32_t _S279 = copy_term_0(*(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_4 + int(4)]) + i_14 * _S271 + kk_0]), int(0), _S277, int(0), kernelContext_44);

#line 1104
								int32_t _S280 = unify_0(*(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[cur_0 + int(5)]) + kk_0]), _S279, &sub_4, kernelContext_44);

#line 1104
								kk_0 = kk_0 + int(1);

#line 1104
								cur_1 = _S280;

#line 1104
							}

#line 1109
							if (cur_1 == int(1)) {
#line 1110
								*(&(kernelContext_44->globalParams_0->H_0)[_S277]) = sub_4;

#line 1110
								int32_t _S281 = sn_0(int(8), kernelContext_44);

#line 1110
								cp_0(_S281, cur_0, int(10), kernelContext_44);

#line 1110
								int32_t _S282 = sn_0(int(2), kernelContext_44);

								*(&(kernelContext_44->globalParams_0->H_0)[_S282 + int(1)]) = _S277;
								*(&(kernelContext_44->globalParams_0->H_0)[_S282 + int(2)]) = _S281;

#line 1115
								sp_20 = int(1);

#line 1115
								mode_3 = int(1);

#line 1115
								res_3 = _S282;

#line 1109
							}

#line 1096
						}

#line 1121
						if (_S260) {
#line 1121
							int32_t _S283 = sn_0(int(8), kernelContext_44);

#line 1121
							cp_0(_S283, cur_0, int(10), kernelContext_44);

							*(&(kernelContext_44->globalParams_0->H_0)[_S283 + int(3)]) = int(-1);

#line 1124
							int32_t _S284 = wait1_0(e_4, *(&(kernelContext_44->globalParams_0->H_0)[_S272]), _S283, kernelContext_44);

#line 1124
							kk_0 = int(1);

#line 1124
							cur_1 = _S284;

#line 1121
						} else {
#line 1121
							kk_0 = mode_3;

#line 1121
							cur_1 = res_3;

#line 1121
						}

#line 1065
						int32_t _S285 = cur_1;

#line 1065
						mode_3 = kk_0;

#line 1065
						cur_1 = cur_0;

#line 1065
						res_3 = _S285;

#line 1089
					} else {
#line 1129
						if (k_4 == int(6)) {
#line 1130
							int32_t *_S286 = (&(kernelContext_44->globalParams_0->H_0)[cur_0 + int(4)]);

#line 1130
							int32_t rel_4 = *_S286;
							int32_t base_0 = int(5) + int(3) * *_S286;
							int32_t *_S287 = (&(kernelContext_44->globalParams_0->W_0)[base_0]);
							int32_t np_0 = (*_S287) & int(2147483647);
							int32_t ns_0 = *(&(kernelContext_44->globalParams_0->W_0)[base_0 + int(1)]);
							int32_t body_0 = *(&(kernelContext_44->globalParams_0->W_0)[base_0 + int(2)]);
							int32_t args_2 = *(&(kernelContext_44->globalParams_0->H_0)[cur_0 + int(5)]);
							int32_t cst_0 = *(&(kernelContext_44->globalParams_0->H_0)[cur_0 + int(1)]);
							if ((*_S287) < int(0)) {
#line 1138
								int32_t _S288 = table_find_0(rel_4, args_2, np_0, *(&(kernelContext_44->globalParams_0->H_0)[cst_0]), kernelContext_44);

								if (_S288 != int(0)) {
#line 1140
									int32_t _S289 = sn_0(int(8), kernelContext_44);

									*(&(kernelContext_44->globalParams_0->H_0)[_S289 + int(6)]) = _S288;
									*(&(kernelContext_44->globalParams_0->H_0)[_S289 + int(7)]) = int(0);
									*(&(kernelContext_44->globalParams_0->H_0)[_S289 + int(5)]) = args_2;
									*(&(kernelContext_44->globalParams_0->H_0)[_S289 + int(1)]) = cst_0;
									*(&(kernelContext_44->globalParams_0->H_0)[_S289 + int(3)]) = int(-1);

#line 1146
									cur_1 = _S289;

#line 1140
								} else {
#line 1140
									int32_t _S290 = alloc_0(int(10), kernelContext_44);

#line 1150
									*(&(kernelContext_44->globalParams_0->H_0)[_S290]) = rel_4;
									*(&(kernelContext_44->globalParams_0->H_0)[_S290 + int(1)]) = np_0;

#line 1151
									int32_t _S291 = key_copy_0(kernelContext_44);

									*(&(kernelContext_44->globalParams_0->H_0)[_S290 + int(2)]) = _S291;
									*(&(kernelContext_44->globalParams_0->H_0)[_S290 + int(3)]) = *(&(kernelContext_44->globalParams_0->R_0)[int(4)]);
									*(&(kernelContext_44->globalParams_0->H_0)[_S290 + int(4)]) = int(0);
									*(&(kernelContext_44->globalParams_0->H_0)[_S290 + int(5)]) = int(0);
									*(&(kernelContext_44->globalParams_0->H_0)[_S290 + int(6)]) = int(0);
									*(&(kernelContext_44->globalParams_0->H_0)[_S290 + int(7)]) = int(0);
									*(&(kernelContext_44->globalParams_0->H_0)[_S290 + int(8)]) = int(0);
									*(&(kernelContext_44->globalParams_0->H_0)[_S290 + int(9)]) = *(&(kernelContext_44->globalParams_0->R_0)[int(3)]);
									*(&(kernelContext_44->globalParams_0->R_0)[int(3)]) = _S290;

#line 1161
									key_put_0(rel_4, _S290, kernelContext_44);

#line 1161
									int32_t _S292 = alloc_0(ns_0 + int(1), kernelContext_44);

#line 1161
									int32_t _S293 = dup_state_0(cst_0, kernelContext_44);

#line 1161
									res_3 = int(0);

#line 1166
									for (;;) {
#line 1166
										if (res_3 < ns_0) {
#line 1166
											_S269 = (*(&(kernelContext_44->globalParams_0->R_0)[int(1)])) == int(0);

#line 1166
										} else {
#line 1166
											_S269 = false;

#line 1166
										}

#line 1166
										if (_S269) {
										} else {
#line 1166
											break;
										}

#line 1167
										if (res_3 < np_0) {
#line 1168
											*(&(kernelContext_44->globalParams_0->H_0)[_S292 + res_3]) = *(&(kernelContext_44->globalParams_0->H_0)[args_2 + res_3]);

#line 1167
										} else {
#line 1167
											int32_t _S294 = mk_0(int(1), kernelContext_44);

											int32_t _S295 = _S293 + int(1);

#line 1171
											*(&(kernelContext_44->globalParams_0->H_0)[_S294 + int(1)]) = *(&(kernelContext_44->globalParams_0->H_0)[_S295]);
											*(&(kernelContext_44->globalParams_0->H_0)[_S295]) = *(&(kernelContext_44->globalParams_0->H_0)[_S295]) + int(1);
											*(&(kernelContext_44->globalParams_0->H_0)[_S292 + res_3]) = _S294;

#line 1167
										}

#line 1167
										res_3 = res_3 + int(1);

#line 1166
									}

#line 1166
									int32_t _S296 = sn_0(int(9), kernelContext_44);

#line 1166
									int32_t _S297 = eval_0(body_0, _S292, _S293, kernelContext_44);

#line 1179
									*(&(kernelContext_44->globalParams_0->H_0)[_S296 + int(2)]) = _S297;
									*(&(kernelContext_44->globalParams_0->H_0)[_S296 + int(6)]) = _S290;
									*(&(kernelContext_44->globalParams_0->H_0)[_S296 + int(5)]) = args_2;

#line 1181
									cur_1 = _S296;

#line 1140
								}

#line 1138
							} else {
#line 1138
								int32_t _S298 = alloc_0(ns_0 + int(1), kernelContext_44);

#line 1138
								int32_t _S299 = dup_state_0(cst_0, kernelContext_44);

#line 1138
								res_3 = int(0);

#line 1188
								for (;;) {
#line 1188
									if (res_3 < ns_0) {
#line 1188
										_S269 = (*(&(kernelContext_44->globalParams_0->R_0)[int(1)])) == int(0);

#line 1188
									} else {
#line 1188
										_S269 = false;

#line 1188
									}

#line 1188
									if (_S269) {
									} else {
#line 1188
										break;
									}

#line 1189
									if (res_3 < np_0) {
#line 1190
										*(&(kernelContext_44->globalParams_0->H_0)[_S298 + res_3]) = *(&(kernelContext_44->globalParams_0->H_0)[args_2 + res_3]);

#line 1189
									} else {
#line 1189
										int32_t _S300 = mk_0(int(1), kernelContext_44);

										int32_t _S301 = _S299 + int(1);

#line 1193
										*(&(kernelContext_44->globalParams_0->H_0)[_S300 + int(1)]) = *(&(kernelContext_44->globalParams_0->H_0)[_S301]);
										*(&(kernelContext_44->globalParams_0->H_0)[_S301]) = *(&(kernelContext_44->globalParams_0->H_0)[_S301]) + int(1);
										*(&(kernelContext_44->globalParams_0->H_0)[_S298 + res_3]) = _S300;

#line 1189
									}

#line 1189
									res_3 = res_3 + int(1);

#line 1188
								}

#line 1188
								int32_t _S302 = eval_0(body_0, _S298, _S299, kernelContext_44);

#line 1188
								cur_1 = _S302;

#line 1138
							}

#line 1129
						} else {
#line 1129
							die_0(int(4), kernelContext_44);

#line 1203
							return int(24);
						}

#line 1203
						mode_3 = mode_2;

#line 1203
						res_3 = res_2;

#line 1089
					}

#line 1089
					sp_20 = sp_19;

#line 1078
				}

#line 1074
			}

#line 1067
		} else {
#line 1209
			if (sp_19 == int(0)) {
#line 1210
				return res_2;
			}
			int32_t sp_21 = sp_19 - int(3);
			int32_t *_S303 = (&(kernelContext_44->globalParams_0->C_0)[sp_21]);

#line 1213
			int32_t fk_1 = *_S303;
			int32_t _S304 = sp_21 + int(1);

#line 1214
			int32_t node_0 = *(&(kernelContext_44->globalParams_0->C_0)[_S304]);
			int32_t _S305 = sp_21 + int(2);

#line 1215
			int32_t saved_0 = *(&(kernelContext_44->globalParams_0->C_0)[_S305]);

			int32_t ak_0 = *(&(kernelContext_44->globalParams_0->H_0)[res_2]);
			if ((*_S303) == int(4)) {
#line 1219
				if (ak_0 == int(1)) {
#line 1220
					int32_t *_S306 = (&(kernelContext_44->globalParams_0->H_0)[node_0 + int(3)]);

#line 1220
					mode_3 = int(0);

#line 1220
					cur_1 = *_S306;

#line 1220
					sp_20 = sp_21;

#line 1220
					res_3 = res_2;

#line 1219
				} else {
					if (ak_0 == int(7)) {
#line 1223
						int32_t _S307 = wait_resume_0(res_2, kernelContext_44);

						if (_S307 != int(0)) {
#line 1225
							int32_t _S308 = mplus_0(*(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(3)]), _S307, kernelContext_44);

#line 1225
							int32_t _S309 = imm_0(_S308, kernelContext_44);

#line 1225
							mode_3 = mode_2;

#line 1225
							cur_1 = cur_0;

#line 1225
							sp_20 = sp_21;

#line 1225
							res_3 = _S309;

#line 1225
						} else {
							int32_t _S310 = sp_21 + int(3);

#line 1228
							if (_S310 > (*(&(kernelContext_44->globalParams_0->R_0)[int(17)]))) {
#line 1228
								die_0(int(1), kernelContext_44);

								return int(24);
							}
							*(&(kernelContext_44->globalParams_0->C_0)[sp_21]) = int(20);
							*(&(kernelContext_44->globalParams_0->C_0)[_S304]) = node_0;
							*(&(kernelContext_44->globalParams_0->C_0)[_S305]) = res_2;

							int32_t *_S311 = (&(kernelContext_44->globalParams_0->H_0)[node_0 + int(3)]);

#line 1236
							mode_3 = int(0);

#line 1236
							cur_1 = *_S311;

#line 1236
							sp_20 = _S310;

#line 1236
							res_3 = res_2;

#line 1225
						}

#line 1223
					} else {
#line 1240
						if (ak_0 == int(3)) {
#line 1241
							if (((*(&(kernelContext_44->globalParams_0->R_0)[int(14)])) & int(1)) == int(0)) {
#line 1241
								int32_t _S312 = mplus_0(*(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(3)]), *(&(kernelContext_44->globalParams_0->H_0)[res_2 + int(2)]), kernelContext_44);

#line 1241
								int32_t _S313 = imm_0(_S312, kernelContext_44);

#line 1241
								res_3 = _S313;

#line 1241
							} else {
#line 1241
								int32_t _S314 = mplus_0(*(&(kernelContext_44->globalParams_0->H_0)[res_2 + int(2)]), *(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(3)]), kernelContext_44);

#line 1241
								int32_t _S315 = imm_0(_S314, kernelContext_44);

#line 1241
								res_3 = _S315;

#line 1241
							}

#line 1240
						} else {
#line 1240
							int32_t _S316 = sn_0(int(2), kernelContext_44);

#line 1248
							*(&(kernelContext_44->globalParams_0->H_0)[_S316 + int(1)]) = *(&(kernelContext_44->globalParams_0->H_0)[res_2 + int(1)]);

#line 1248
							int32_t _S317 = mplus_0(*(&(kernelContext_44->globalParams_0->H_0)[res_2 + int(2)]), *(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(3)]), kernelContext_44);

							*(&(kernelContext_44->globalParams_0->H_0)[_S316 + int(2)]) = _S317;

#line 1250
							res_3 = _S316;

#line 1240
						}

#line 1240
						mode_3 = mode_2;

#line 1240
						cur_1 = cur_0;

#line 1240
						sp_20 = sp_21;

#line 1223
					}

#line 1219
				}

#line 1218
			} else {
#line 1256
				if (fk_1 == int(20)) {
#line 1257
					if (ak_0 == int(7)) {
#line 1257
						int32_t _S318 = wait_merge_0(res_2, saved_0, kernelContext_44);

#line 1257
						res_3 = _S318;

#line 1257
					} else {
						if (ak_0 == int(1)) {
#line 1260
							res_3 = saved_0;

#line 1260
						} else {
							if (ak_0 == int(3)) {
#line 1263
								int32_t _S319 = mplus_0(saved_0, *(&(kernelContext_44->globalParams_0->H_0)[res_2 + int(2)]), kernelContext_44);

#line 1263
								int32_t _S320 = imm_0(_S319, kernelContext_44);

#line 1263
								res_3 = _S320;

#line 1263
							} else {
#line 1263
								int32_t _S321 = sn_0(int(2), kernelContext_44);

								*(&(kernelContext_44->globalParams_0->H_0)[_S321 + int(1)]) = *(&(kernelContext_44->globalParams_0->H_0)[res_2 + int(1)]);

#line 1267
								int32_t _S322 = mplus_0(*(&(kernelContext_44->globalParams_0->H_0)[res_2 + int(2)]), saved_0, kernelContext_44);

								*(&(kernelContext_44->globalParams_0->H_0)[_S321 + int(2)]) = _S322;

#line 1269
								res_3 = _S321;

#line 1263
							}

#line 1260
						}

#line 1257
					}

#line 1257
					mode_3 = mode_2;

#line 1257
					cur_1 = cur_0;

#line 1256
				} else {
#line 1275
					if (fk_1 == int(5)) {
#line 1276
						int32_t g_1 = *(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(4)]);
						int32_t f_2 = *(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(5)]);
						if (ak_0 == int(1)) {
#line 1278
							mode_3 = mode_2;

#line 1278
							cur_1 = cur_0;

#line 1278
							res_3 = int(24);

#line 1278
						} else {
							if (ak_0 == int(3)) {
#line 1281
								int32_t _S323 = bind_0(*(&(kernelContext_44->globalParams_0->H_0)[res_2 + int(2)]), g_1, f_2, kernelContext_44);

#line 1281
								int32_t _S324 = imm_0(_S323, kernelContext_44);

#line 1281
								mode_3 = mode_2;

#line 1281
								cur_1 = cur_0;

#line 1281
								res_3 = _S324;

#line 1281
							} else {
								if (ak_0 == int(7)) {
#line 1284
									int32_t _S325 = wait_resume_0(res_2, kernelContext_44);

									if (_S325 != int(0)) {
#line 1286
										int32_t _S326 = bind_0(_S325, g_1, f_2, kernelContext_44);

#line 1286
										int32_t _S327 = imm_0(_S326, kernelContext_44);

#line 1286
										res_3 = _S327;

#line 1286
									} else {
#line 1286
										int32_t _S328 = wait_map_0(res_2, int(5), g_1, f_2, int(0), kernelContext_44);

#line 1286
										res_3 = _S328;

#line 1286
									}

#line 1286
									mode_3 = mode_2;

#line 1286
									cur_1 = cur_0;

#line 1284
								} else {
#line 1284
									int32_t _S329 = eval_0(g_1, f_2, *(&(kernelContext_44->globalParams_0->H_0)[res_2 + int(1)]), kernelContext_44);

#line 1284
									int32_t _S330 = bind_0(*(&(kernelContext_44->globalParams_0->H_0)[res_2 + int(2)]), g_1, f_2, kernelContext_44);

#line 1284
									int32_t _S331 = mplus_0(_S329, _S330, kernelContext_44);

#line 1284
									mode_3 = int(0);

#line 1284
									cur_1 = _S331;

#line 1284
									res_3 = res_2;

#line 1284
								}

#line 1281
							}

#line 1278
						}

#line 1275
					} else {
#line 1300
						if (ak_0 == int(1)) {
#line 1300
							mode_3 = mode_2;

#line 1300
							cur_1 = cur_0;

#line 1300
							res_3 = int(24);

#line 1300
						} else {
							if (ak_0 == int(3)) {
#line 1303
								int32_t _S332 = sn_0(int(9), kernelContext_44);

#line 1303
								cp_0(_S332, node_0, int(10), kernelContext_44);

								*(&(kernelContext_44->globalParams_0->H_0)[_S332 + int(2)]) = *(&(kernelContext_44->globalParams_0->H_0)[res_2 + int(2)]);

#line 1306
								int32_t _S333 = imm_0(_S332, kernelContext_44);

#line 1306
								mode_3 = mode_2;

#line 1306
								cur_1 = cur_0;

#line 1306
								res_3 = _S333;

#line 1303
							} else {
								if (ak_0 == int(7)) {
#line 1309
									int32_t _S334 = wait_resume_0(res_2, kernelContext_44);

									if (_S334 != int(0)) {
#line 1311
										int32_t _S335 = sn_0(int(9), kernelContext_44);

#line 1311
										cp_0(_S335, node_0, int(10), kernelContext_44);

										*(&(kernelContext_44->globalParams_0->H_0)[_S335 + int(2)]) = _S334;

#line 1314
										int32_t _S336 = imm_0(_S335, kernelContext_44);

#line 1314
										res_3 = _S336;

#line 1311
									} else {
#line 1311
										int32_t _S337 = wait_map_0(res_2, int(9), int(0), *(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(5)]), *(&(kernelContext_44->globalParams_0->H_0)[node_0 + int(6)]), kernelContext_44);

#line 1311
										res_3 = _S337;

#line 1311
									}

#line 1311
									mode_3 = mode_2;

#line 1311
									cur_1 = cur_0;

#line 1309
								} else {
#line 1309
									int32_t _S338 = sn_0(int(9), kernelContext_44);

#line 1309
									cp_0(_S338, node_0, int(10), kernelContext_44);

#line 1322
									*(&(kernelContext_44->globalParams_0->H_0)[_S338 + int(2)]) = *(&(kernelContext_44->globalParams_0->H_0)[res_2 + int(2)]);
									int32_t *_S339 = (&(kernelContext_44->globalParams_0->H_0)[node_0 + int(6)]);

#line 1323
									int32_t e_5 = *_S339;
									int32_t *_S340 = (&(kernelContext_44->globalParams_0->H_0)[*_S339 + int(1)]);

#line 1324
									int32_t n_8 = *_S340;
									int32_t *_S341 = (&(kernelContext_44->globalParams_0->H_0)[res_2 + int(1)]);

#line 1325
									int32_t ast_0 = *_S341;
									int32_t *_S342 = (&(kernelContext_44->globalParams_0->H_0)[*_S341]);

#line 1326
									int32_t asub_0 = *_S342;
									int32_t _S343 = node_0 + int(5);

#line 1327
									key_args_0(*(&(kernelContext_44->globalParams_0->H_0)[_S343]), *_S340, *_S342, kernelContext_44);

#line 1327
									sp_20 = int(0);

#line 1327
									kk_0 = int(0);

									for (;;) {
#line 1330
										int32_t _S344 = e_5 + int(7);

#line 1330
										_S261 = _S344;

#line 1330
										if (sp_20 < (*(&(kernelContext_44->globalParams_0->H_0)[_S344]))) {
#line 1330
											_S262 = kk_0 == int(0);

#line 1330
										} else {
#line 1330
											_S262 = false;

#line 1330
										}

#line 1330
										if (_S262) {
										} else {
#line 1330
											break;
										}

#line 1330
										int32_t _S345 = key_eq_0(*(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(5)]) + sp_20]), *(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(6)]) + sp_20]), kernelContext_44);

#line 1330
										sp_20 = sp_20 + int(1);

#line 1330
										kk_0 = _S345;

#line 1330
									}

									if (kk_0 == int(1)) {
#line 1334
										mode_3 = int(0);

#line 1334
										cur_1 = _S338;

#line 1334
										res_3 = res_2;

#line 1334
									} else {
										int32_t _S346 = e_5 + int(8);

#line 1338
										if ((*(&(kernelContext_44->globalParams_0->H_0)[_S261])) == (*(&(kernelContext_44->globalParams_0->H_0)[_S346]))) {
#line 1339
											if ((*(&(kernelContext_44->globalParams_0->H_0)[_S346])) != int(0)) {
#line 1339
												mode_3 = *(&(kernelContext_44->globalParams_0->H_0)[_S346]) * int(2);

#line 1339
											} else {
#line 1339
												mode_3 = int(8);

#line 1339
											}
											if (n_8 != int(0)) {
#line 1340
												cur_1 = n_8;

#line 1340
											} else {
#line 1340
												cur_1 = int(1);

#line 1340
											}

#line 1340
											int32_t _S347 = alloc_0(mode_3 * cur_1, kernelContext_44);

#line 1340
											int32_t _S348 = alloc_0(mode_3, kernelContext_44);

#line 1340
											int32_t _S349 = alloc_0(mode_3, kernelContext_44);

#line 1340
											res_3 = int(0);

#line 1345
											for (;;) {
#line 1345
												if (res_3 < (*(&(kernelContext_44->globalParams_0->H_0)[_S261]) * n_8)) {
#line 1345
													_S263 = (*(&(kernelContext_44->globalParams_0->R_0)[int(1)])) == int(0);

#line 1345
												} else {
#line 1345
													_S263 = false;

#line 1345
												}

#line 1345
												if (_S263) {
												} else {
#line 1345
													break;
												}

#line 1346
												*(&(kernelContext_44->globalParams_0->H_0)[_S347 + res_3]) = *(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(4)]) + res_3]);

#line 1346
												res_3 = res_3 + int(1);

#line 1345
											}

#line 1345
											int32_t i_15 = int(0);

#line 1350
											for (;;) {
#line 1350
												if (i_15 < (*(&(kernelContext_44->globalParams_0->H_0)[_S261]))) {
#line 1350
													_S264 = (*(&(kernelContext_44->globalParams_0->R_0)[int(1)])) == int(0);

#line 1350
												} else {
#line 1350
													_S264 = false;

#line 1350
												}

#line 1350
												if (_S264) {
												} else {
#line 1350
													break;
												}

#line 1351
												*(&(kernelContext_44->globalParams_0->H_0)[_S348 + i_15]) = *(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(5)]) + i_15]);
												*(&(kernelContext_44->globalParams_0->H_0)[_S349 + i_15]) = *(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(6)]) + i_15]);

#line 1352
												i_15 = i_15 + int(1);

#line 1350
											}

#line 1355
											*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(4)]) = _S347;
											*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(5)]) = _S348;
											*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(6)]) = _S349;
											*(&(kernelContext_44->globalParams_0->H_0)[_S346]) = mode_3;

#line 1338
										}

#line 1338
										int32_t _S350 = key_copy_0(kernelContext_44);

#line 1361
										*(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(5)]) + *(&(kernelContext_44->globalParams_0->H_0)[_S261])]) = _S350;
										*(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(6)]) + *(&(kernelContext_44->globalParams_0->H_0)[_S261])]) = *(&(kernelContext_44->globalParams_0->R_0)[int(4)]);
										*(&(kernelContext_44->globalParams_0->R_0)[int(6)]) = int(0);

#line 1363
										res_3 = int(0);

										for (;;) {
#line 1365
											if (res_3 < n_8) {
#line 1365
												_S263 = (*(&(kernelContext_44->globalParams_0->R_0)[int(1)])) == int(0);

#line 1365
											} else {
#line 1365
												_S263 = false;

#line 1365
											}

#line 1365
											if (_S263) {
											} else {
#line 1365
												break;
											}

#line 1365
											int32_t _S351 = copy_term_0(*(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[_S343]) + res_3]), asub_0, ast_0, int(1), kernelContext_44);

											*(&(kernelContext_44->globalParams_0->H_0)[*(&(kernelContext_44->globalParams_0->H_0)[e_5 + int(4)]) + *(&(kernelContext_44->globalParams_0->H_0)[_S261]) * n_8 + res_3]) = _S351;

#line 1367
											res_3 = res_3 + int(1);

#line 1365
										}

#line 1370
										*(&(kernelContext_44->globalParams_0->H_0)[_S261]) = *(&(kernelContext_44->globalParams_0->H_0)[_S261]) + int(1);

#line 1370
										int32_t _S352 = sn_0(int(2), kernelContext_44);

										*(&(kernelContext_44->globalParams_0->H_0)[_S352 + int(1)]) = ast_0;
										*(&(kernelContext_44->globalParams_0->H_0)[_S352 + int(2)]) = _S338;

#line 1373
										mode_3 = mode_2;

#line 1373
										cur_1 = cur_0;

#line 1373
										res_3 = _S352;

#line 1334
									}

#line 1309
								}

#line 1303
							}

#line 1300
						}

#line 1275
					}

#line 1256
				}

#line 1256
				sp_20 = sp_21;

#line 1218
			}

#line 1067
		}

#line 1067
		mode_2 = mode_3;

#line 1067
		cur_0 = cur_1;

#line 1067
		sp_19 = sp_20;

#line 1067
		res_2 = res_3;

#line 1066
	}

#line 1384
	return int(24);
}

#line 1567
void _main_0(void *_S353, void *entryPointParams_0, void *globalParams_1) {
#line 1567
	KernelContext_0 kernelContext_45;

#line 1567
	(&kernelContext_45)->globalParams_0 = (slang_bit_cast<GlobalParams_0 *>(globalParams_1));
	int32_t *_S354 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(7)]);

#line 1568
	int32_t cmd_0 = *_S354;

#line 1568
	int32_t i_16;

#line 1568
	bool _S355;
	if ((*_S354) == int(1)) {
#line 1570
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(0)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(2)]) = int(200000000);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(24)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(3)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(4)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(5)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(6)]) = int(0);

#line 1577
		i_16 = int(0);

		for (;;) {
#line 1579
			if (i_16 < int(64)) {
			} else {
#line 1579
				break;
			}

#line 1580
			*(&((&kernelContext_45)->globalParams_0->H_0)[i_16]) = int(0);

#line 1580
			i_16 = i_16 + int(1);

#line 1579
		}

		*(&((&kernelContext_45)->globalParams_0->H_0)[int(16)]) = int(6);
		*(&((&kernelContext_45)->globalParams_0->H_0)[int(24)]) = int(1);
		*(&((&kernelContext_45)->globalParams_0->H_0)[int(40)]) = int(1);
		int32_t *_S356 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(34)]);

#line 1586
		int32_t _S357 = alloc_0(*(&((&kernelContext_45)->globalParams_0->W_0)[int(3)]) + int(1), &kernelContext_45);

#line 1586
		*_S356 = _S357;

#line 1586
		i_16 = int(0);

		for (;;) {
#line 1588
			if (i_16 < (*(&((&kernelContext_45)->globalParams_0->W_0)[int(3)]))) {
#line 1588
				_S355 = (*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 1588
			} else {
#line 1588
				_S355 = false;

#line 1588
			}

#line 1588
			if (_S355) {
			} else {
#line 1588
				break;
			}

#line 1588
			int32_t _S358 = konst_new_0(i_16, &kernelContext_45);

			*(&((&kernelContext_45)->globalParams_0->H_0)[*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(34)]) + i_16]) = _S358;

#line 1590
			i_16 = i_16 + int(1);

#line 1588
		}

#line 1588
		int32_t _S359 = alloc_0(int(4), &kernelContext_45);

#line 1594
		*(&((&kernelContext_45)->globalParams_0->H_0)[_S359]) = int(40);
		*(&((&kernelContext_45)->globalParams_0->H_0)[_S359 + int(1)]) = int(0);
		*(&((&kernelContext_45)->globalParams_0->H_0)[_S359 + int(2)]) = int(0);
		*(&((&kernelContext_45)->globalParams_0->H_0)[_S359 + int(3)]) = int(0);
		*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(12)]) = _S359;

#line 1569
	} else {
#line 1600
		if (cmd_0 == int(5)) {
#line 1600
			reroot_0(*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]), &kernelContext_45);

#line 1600
		} else {
			if (cmd_0 == int(6)) {
#line 1604
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(24)]) = int(1);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(28)]) = int(0);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(29)]) = int(0);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(26)]) = int(0);
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(27)]) = int(0);
				int32_t *_S360 = (&((&kernelContext_45)->globalParams_0->W_0)[int(6)]);

#line 1609
				int32_t ns_1 = *_S360;

#line 1609
				int32_t _S361 = alloc_0(*_S360 + int(1), &kernelContext_45);

#line 1609
				i_16 = int(0);

				for (;;) {
#line 1612
					if (i_16 < ns_1) {
#line 1612
						_S355 = (*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 1612
					} else {
#line 1612
						_S355 = false;

#line 1612
					}

#line 1612
					if (_S355) {
					} else {
#line 1612
						break;
					}

#line 1612
					int32_t _S362 = mk_0(int(1), &kernelContext_45);

					*(&((&kernelContext_45)->globalParams_0->H_0)[_S362 + int(1)]) = i_16;
					*(&((&kernelContext_45)->globalParams_0->H_0)[_S361 + i_16]) = _S362;

#line 1615
					i_16 = i_16 + int(1);

#line 1612
				}

#line 1618
				*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(30)]) = _S361;
				int32_t *_S363 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(25)]);

#line 1619
				int32_t _S364 = push_0(*(&((&kernelContext_45)->globalParams_0->W_0)[int(7)]), int(0), &kernelContext_45);

#line 1619
				*_S363 = _S364;

#line 1619
				int32_t _S365 = dfs_0(int(0), &kernelContext_45);

#line 1603
			} else {
#line 1622
				if (cmd_0 == int(7)) {
#line 1622
					int32_t _S366 = dfs_0(int(1), &kernelContext_45);

#line 1622
				} else {
					if (cmd_0 == int(2)) {
#line 1625
						int32_t _S367 = sn_0(int(6), &kernelContext_45);

						*(&((&kernelContext_45)->globalParams_0->H_0)[_S367 + int(4)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]);
						*(&((&kernelContext_45)->globalParams_0->H_0)[_S367 + int(5)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(9)]);
						*(&((&kernelContext_45)->globalParams_0->H_0)[_S367 + int(1)]) = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(10)]);
						int32_t *_S368 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(13)]);

#line 1630
						int32_t _S369 = imm_0(_S367, &kernelContext_45);

#line 1630
						*_S368 = _S369;

#line 1625
					} else {
#line 1632
						if (cmd_0 == int(3)) {
#line 1633
							int32_t _S370 = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(13)]);
							*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(11)]) = int(0);

#line 1634
							i_16 = int(1);

#line 1634
							int32_t s_8 = _S370;

							for (;;) {
#line 1636
								if (i_16 == int(1)) {
#line 1636
									_S355 = (*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(1)])) == int(0);

#line 1636
								} else {
#line 1636
									_S355 = false;

#line 1636
								}

#line 1636
								if (_S355) {
								} else {
#line 1636
									break;
								}

#line 1636
								int32_t _S371 = whnf_0(s_8, &kernelContext_45);

								int32_t *_S372 = (&((&kernelContext_45)->globalParams_0->H_0)[_S371]);

#line 1638
								int32_t k_5 = *_S372;

#line 1638
								int32_t go_4;

#line 1638
								int32_t s_9;
								if ((*_S372) == int(1)) {
#line 1639
									go_4 = int(0);

#line 1639
									s_9 = _S371;

#line 1639
								} else {
									if (k_5 == int(3)) {
#line 1643
										int32_t *_S373 = (&((&kernelContext_45)->globalParams_0->H_0)[_S371 + int(2)]);

#line 1643
										go_4 = i_16;

#line 1643
										s_9 = *_S373;

#line 1642
									} else {
										if (k_5 == int(7)) {
#line 1645
											int32_t _S374 = wait_resume_0(_S371, &kernelContext_45);

											if (_S374 == int(0)) {
#line 1647
												go_4 = int(0);

#line 1647
												s_9 = _S371;

#line 1647
											} else {
#line 1647
												go_4 = i_16;

#line 1647
												s_9 = _S374;

#line 1647
											}

#line 1645
										} else {
#line 1653
											*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(12)]) = *(&((&kernelContext_45)->globalParams_0->H_0)[_S371 + int(1)]);
											*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(13)]) = *(&((&kernelContext_45)->globalParams_0->H_0)[_S371 + int(2)]);
											*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(11)]) = int(1);

#line 1655
											go_4 = int(0);

#line 1655
											s_9 = _S371;

#line 1645
										}

#line 1642
									}

#line 1639
								}

#line 1639
								i_16 = go_4;

#line 1639
								s_8 = s_9;

#line 1636
							}

#line 1632
						} else {
#line 1662
							int32_t sub_5 = *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(10)]);
							int32_t *_S375 = (&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(11)]);

#line 1663
							int32_t _S376 = unify_0(*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(8)]), *(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(9)]), &sub_5, &kernelContext_45);

#line 1663
							*_S375 = _S376;
							*(&((slang_bit_cast<GlobalParams_0 *>(globalParams_1))->R_0)[int(10)]) = sub_5;

#line 1632
						}

#line 1625
					}

#line 1622
				}

#line 1603
			}

#line 1600
		}

#line 1569
	}

#line 1671
	return;
}

// [numthreads(1, 1, 1)]
SLANG_PRELUDE_EXPORT
void main_0_Thread(ComputeThreadVaryingInput *varyingInput, void *entryPointParams, void *globalParams) {
	_main_0(varyingInput, entryPointParams, globalParams);
}
// [numthreads(1, 1, 1)]
SLANG_PRELUDE_EXPORT
void main_0_Group(ComputeVaryingInput *varyingInput, void *entryPointParams, void *globalParams) {
	ComputeThreadVaryingInput threadInput = {};
	threadInput.groupID = varyingInput->startGroupID;
	_main_0(&threadInput, entryPointParams, globalParams);
}
// [numthreads(1, 1, 1)]
SLANG_PRELUDE_EXPORT
void main_0(ComputeVaryingInput *varyingInput, void *entryPointParams, void *globalParams) {
	ComputeVaryingInput vi = *varyingInput;
	ComputeVaryingInput groupVaryingInput = {};
	for (uint32_t z = vi.startGroupID.z; z < vi.endGroupID.z; ++z) {
		groupVaryingInput.startGroupID.z = z;
		for (uint32_t y = vi.startGroupID.y; y < vi.endGroupID.y; ++y) {
			groupVaryingInput.startGroupID.y = y;
			for (uint32_t x = vi.startGroupID.x; x < vi.endGroupID.x; ++x) {
				groupVaryingInput.startGroupID.x = x;
				main_0_Group(&groupVaryingInput, entryPointParams, globalParams);
			}
		}
	}
}
