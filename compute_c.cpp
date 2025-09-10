#include <ap_int.h>

void compute_c(ap_int<16> a, ap_int<16> b, ap_int<16> &c) {
	#pragma HLS INTERFACE ap_none port = a
	#pragma HLS INTERFACE ap_none port = b
	#pragma HLS INTERFACE ap_none port = c
	#pragma HLS INTERFACE ap_ctrl_none port = return

	ap_int<32> asq = (ap_int<32>)a * (ap_int<32>)a;
	ap_int<32> bsq = (ap_int<32>)b * (ap_int<32>)b;
	ap_int<32> result = asq - bsq;

	if (result < 0) {
		result = 0;
	}

	ap_int<16> temp = 0;
	for (int i = 0; i < 32768; i++) {
		ap_int<32> sq = (ap_int<32>)i * (ap_int<32>)i;
		if (sq > result) {
			break;
		}
		temp = (ap_int<16>)i;
	}
	c = temp;
}
