/* ------------------------------------------------------------
name: "chain"
Code generated with Faust 2.88.0 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 1 -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __mydsp_H__
#define  __mydsp_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>
#ifndef FAUST_INT_WRAP
#define FAUST_INT_WRAP
inline int faust_wrap_add(int a, int b) { return int((unsigned int)a + (unsigned int)b); }
inline int faust_wrap_sub(int a, int b) { return int((unsigned int)a - (unsigned int)b); }
inline int faust_wrap_mul(int a, int b) { return int((unsigned int)a * (unsigned int)b); }
#endif


#ifndef FAUSTCLASS 
#define FAUSTCLASS mydsp
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

#if defined(_WIN32)
#define RESTRICT __restrict
#else
#define RESTRICT __restrict__
#endif

static float mydsp_faustpower2_f(float value) {
	return value * value;
}

class mydsp : public dsp {
	
 private:
	
	FAUSTFLOAT fEntry0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst6;
	float fConst7;
	float fConst8;
	float fConst9;
	float fConst10;
	float fConst11;
	float fConst12;
	FAUSTFLOAT fEntry1;
	float fConst13;
	FAUSTFLOAT fEntry2;
	FAUSTFLOAT fEntry3;
	float fConst14;
	float fConst15;
	FAUSTFLOAT fEntry4;
	float fRec5[3];
	float fRec4[3];
	float fVec0[2];
	float fRec3[2];
	float fRec2[3];
	float fRec7[2];
	float fRec6[3];
	FAUSTFLOAT fEntry5;
	FAUSTFLOAT fEntry6;
	float fConst16;
	float fConst17;
	float fRec8[2];
	float fConst18;
	float fConst19;
	float fConst20;
	float fRec10[2];
	float fRec9[2];
	float fConst21;
	float fConst22;
	float fConst23;
	float fConst24;
	float fRec12[2];
	float fRec11[2];
	float fConst25;
	float fConst26;
	float fRec1[3];
	float fConst27;
	float fConst28;
	float fConst29;
	float fVec1[2];
	float fRec0[2];
	float fRec13[2];
	float fVec2[2];
	FAUSTFLOAT fEntry7;
	float fConst30;
	float fConst31;
	float fConst32;
	float fConst33;
	float fConst34;
	float fConst35;
	float fConst36;
	float fConst37;
	float fConst38;
	float fConst39;
	float fConst40;
	float fConst41;
	float fRec17[2];
	float fRec16[2];
	float fConst42;
	float fRec15[3];
	float fConst43;
	float fConst44;
	float fConst45;
	float fVec3[2];
	float fRec14[2];
	float fVec4[2];
	float fConst46;
	float fConst47;
	float fConst48;
	float fRec18[2];
	float fRec19[2];
	int IOTA0;
	float fVec5[4096];
	int iConst49;
	float fConst50;
	float fConst51;
	float fConst52;
	float fConst53;
	float fConst54;
	float fConst55;
	float fConst56;
	float fConst57;
	float fConst58;
	float fVec6[2];
	float fConst59;
	float fConst60;
	float fRec21[3];
	float fConst61;
	float fRec20[3];
	float fConst62;
	float fConst63;
	float fConst64;
	float fVec7[4096];
	FAUSTFLOAT fEntry8;
	float fConst65;
	float fConst66;
	float fConst67;
	float fRec22[2];
	float fRec23[2];
	float fRec24[2];
	float fRec25[2];
	float fConst68;
	float fConst69;
	float fConst70;
	float fConst71;
	float fConst72;
	float fConst73;
	float fConst74;
	float fConst75;
	float fConst76;
	float fConst77;
	float fConst78;
	float fConst79;
	float fRec26[2];
	int iConst80;
	float fVec8[4096];
	int iConst81;
	float fVec9[65536];
	float fConst82;
	int iConst83;
	float fRec28[2];
	float fRec29[2];
	float fConst84;
	float fConst85;
	float fConst86;
	float fConst87;
	float fConst88;
	float fConst89;
	float fConst90;
	float fConst91;
	float fConst92;
	float fConst93;
	float fConst94;
	float fRec30[2];
	float fRec31[2];
	float fRec32[2];
	float fVec10[65536];
	float fConst95;
	int iConst96;
	float fConst97;
	float fConst98;
	float fConst99;
	float fConst100;
	float fConst101;
	float fConst102;
	float fConst103;
	float fConst104;
	float fConst105;
	float fConst106;
	float fConst107;
	float fRec34[2];
	float fConst108;
	float fConst109;
	float fConst110;
	float fConst111;
	float fConst112;
	float fConst113;
	float fConst114;
	float fConst115;
	float fConst116;
	float fConst117;
	float fConst118;
	float fRec35[2];
	float fConst119;
	float fConst120;
	float fConst121;
	float fConst122;
	float fConst123;
	float fConst124;
	float fConst125;
	float fConst126;
	float fConst127;
	float fConst128;
	float fConst129;
	float fRec36[2];
	float fVec11[4096];
	int iConst130;
	float fRec37[2];
	float fVec12[32768];
	float fConst131;
	int iConst132;
	float fVec13[4096];
	int iConst133;
	float fRec38[2];
	float fVec14[65536];
	float fConst134;
	int iConst135;
	float fVec15[8192];
	float fVec16[32768];
	float fConst136;
	int iConst137;
	float fVec17[4096];
	float fConst138;
	float fConst139;
	float fConst140;
	float fConst141;
	float fConst142;
	float fConst143;
	float fConst144;
	float fConst145;
	float fConst146;
	float fConst147;
	float fConst148;
	float fRec42[2];
	float fConst149;
	float fConst150;
	float fConst151;
	float fConst152;
	float fConst153;
	float fConst154;
	float fConst155;
	float fConst156;
	float fConst157;
	float fConst158;
	float fConst159;
	float fRec43[2];
	float fVec18[8192];
	int iConst160;
	float fRec44[2];
	int iConst161;
	float fRec45[2];
	float fVec19[32768];
	float fConst162;
	int iConst163;
	float fVec20[8192];
	float fVec21[65536];
	float fConst164;
	int iConst165;
	float fVec22[8192];
	float fConst166;
	float fConst167;
	float fConst168;
	float fConst169;
	float fConst170;
	float fConst171;
	float fConst172;
	float fConst173;
	float fConst174;
	float fConst175;
	float fConst176;
	float fRec48[2];
	int iConst177;
	float fRec49[2];
	float fVec23[65536];
	float fConst178;
	int iConst179;
	float fVec24[8192];
	int iConst180;
	float fRec50[2];
	int iConst181;
	float fRec52[2];
	int iConst182;
	float fRec53[2];
	float fRec54[3];
	float fRec55[3];
	float fRec56[3];
	float fRec57[3];
	float fRec58[3];
	float fRec59[3];
	float fRec60[3];
	float fRec61[3];
	int iConst183;
	float fConst184;
	float fConst185;
	float fConst186;
	float fConst187;
	float fConst188;
	float fRec64[2];
	float fRec63[2];
	float fRec62[131072];
	float fConst189;
	float fConst190;
	float fRec65[2];
	
 public:
	mydsp() {
	}
	
	mydsp(const mydsp&) = default;
	
	virtual ~mydsp() = default;
	
	mydsp& operator=(const mydsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("aanl.lib/ADAA1:author", "Dario Sanfilippo");
		m->declare("aanl.lib/ADAA1:copyright", "Copyright (C) 2021 Dario Sanfilippo     <sanfilippo.dario@gmail.com>");
		m->declare("aanl.lib/ADAA1:license", "MIT");
		m->declare("aanl.lib/name", "Faust Antialiased Nonlinearities");
		m->declare("aanl.lib/tanh1:author", "Dario Sanfilippo");
		m->declare("aanl.lib/tanh1:copyright", "Copyright (C) 2021 Dario Sanfilippo     <sanfilippo.dario@gmail.com>");
		m->declare("aanl.lib/tanh1:license", "MIT");
		m->declare("aanl.lib/version", "1.5.0");
		m->declare("analyzers.lib/amp_follower_ar:author", "Jonatan Liljedahl, revised by Romain Michon");
		m->declare("analyzers.lib/name", "Faust Analyzer Library");
		m->declare("analyzers.lib/version", "1.4.0");
		m->declare("basics.lib/bypass1:author", "Julius Smith");
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.23.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 1 -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("compressors.lib/compression_gain_mono:author", "Julius O. Smith III");
		m->declare("compressors.lib/compression_gain_mono:copyright", "Copyright (C) 2014-2020 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("compressors.lib/compression_gain_mono:license", "LicenseRef-STK-4.3");
		m->declare("compressors.lib/compressor_lad_mono:author", "Julius O. Smith III");
		m->declare("compressors.lib/compressor_lad_mono:copyright", "Copyright (C) 2014-2020 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("compressors.lib/compressor_lad_mono:license", "LicenseRef-STK-4.3");
		m->declare("compressors.lib/compressor_mono:author", "Julius O. Smith III");
		m->declare("compressors.lib/compressor_mono:copyright", "Copyright (C) 2014-2020 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("compressors.lib/compressor_mono:license", "LicenseRef-STK-4.3");
		m->declare("compressors.lib/name", "Faust Compressor Effect Library");
		m->declare("compressors.lib/peak_compression_gain_mono_db:author", "Bart Brouns");
		m->declare("compressors.lib/peak_compression_gain_mono_db:license", "GPL-3.0-only");
		m->declare("compressors.lib/version", "1.6.0");
		m->declare("delays.lib/name", "Faust Delay Library");
		m->declare("delays.lib/version", "1.2.0");
		m->declare("filename", "chain.dsp");
		m->declare("filters.lib/allpass_comb:author", "Julius O. Smith III");
		m->declare("filters.lib/allpass_comb:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/allpass_comb:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/filterbank:author", "Julius O. Smith III");
		m->declare("filters.lib/filterbank:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/filterbank:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/fir:author", "Julius O. Smith III");
		m->declare("filters.lib/fir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/fir:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/highpass:author", "Julius O. Smith III");
		m->declare("filters.lib/highpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/highpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/highshelf:author", "Julius O. Smith III");
		m->declare("filters.lib/highshelf:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/highshelf:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/iir:author", "Julius O. Smith III");
		m->declare("filters.lib/iir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/iir:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowpass0_highpass1:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass0_highpass1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass0_highpass1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowpass:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/peak_eq:author", "Julius O. Smith III");
		m->declare("filters.lib/peak_eq:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/peak_eq:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/peak_eq_cq:author", "Julius O. Smith III");
		m->declare("filters.lib/peak_eq_cq:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/peak_eq_cq:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf1:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf1s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1s:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf2:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf2s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2s:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/version", "1.9.0");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "chain");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.0");
		m->declare("reverbs.lib/name", "Faust Reverb Library");
		m->declare("reverbs.lib/version", "1.5.1");
		m->declare("routes.lib/hadamard:author", "Remy Muller, revised by Romain Michon");
		m->declare("routes.lib/name", "Faust Signal Routing Library");
		m->declare("routes.lib/version", "1.4.0");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/onePoleSwitching:author", "Jonatan Liljedahl, revised by Dario Sanfilippo");
		m->declare("signals.lib/onePoleSwitching:licence", "LicenseRef-STK-4.3");
		m->declare("signals.lib/version", "1.7.0");
	}

	virtual int getNumInputs() {
		return 5;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	
	static void classInit(int sample_rate) {
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)));
		fConst1 = std::tan(25132.742f / fConst0);
		fConst2 = 1.0f / fConst1;
		fConst3 = 1.0f / (fConst2 + 1.0f);
		fConst4 = 1.0f - fConst2;
		fConst5 = std::tan(942.4778f / fConst0);
		fConst6 = 1.0f / fConst5;
		fConst7 = fConst0 * std::sin(1884.9556f / fConst0);
		fConst8 = 1186.5093f / fConst7;
		fConst9 = (fConst6 + fConst8) / fConst5 + 1.0f;
		fConst10 = 1.0f / (fConst1 * fConst9);
		fConst11 = 2.0f * (1.0f - 1.0f / mydsp_faustpower2_f(fConst5));
		fConst12 = 2.3561945f / fConst0;
		fConst13 = 3.1415927f / fConst0;
		fConst14 = 1.0471976f / fConst0;
		fConst15 = 6.2831855f / fConst0;
		fConst16 = std::exp(-(1e+03f / fConst0));
		fConst17 = std::exp(-(16.666666f / fConst0));
		fConst18 = std::exp(-(666.6667f / fConst0));
		fConst19 = 0.75f * (1.0f - fConst18);
		fConst20 = std::exp(-(333.33334f / fConst0));
		fConst21 = std::exp(-(8e+01f / fConst0));
		fConst22 = 0.6f * (1.0f - fConst21);
		fConst23 = std::exp(-(5.0f / fConst0));
		fConst24 = std::exp(-(4e+01f / fConst0));
		fConst25 = 1.0f / fConst9;
		fConst26 = (fConst6 - fConst8) / fConst5 + 1.0f;
		fConst27 = 942.4778f / fConst7;
		fConst28 = (fConst6 + fConst27) / fConst5 + 1.0f;
		fConst29 = (fConst6 - fConst27) / fConst5 + 1.0f;
		fConst30 = 1.0f / std::tan(15707.963f / fConst0);
		fConst31 = 1.0f / (fConst30 + 1.0f);
		fConst32 = 1.0f - fConst30;
		fConst33 = std::tan(376.99112f / fConst0);
		fConst34 = 1.0f / fConst33;
		fConst35 = fConst0 * std::sin(753.98224f / fConst0);
		fConst36 = 376.99112f / fConst35;
		fConst37 = 1.0f / ((fConst34 + fConst36) / fConst33 + 1.0f);
		fConst38 = 2.0f * (1.0f - 1.0f / mydsp_faustpower2_f(fConst33));
		fConst39 = 0.9f * (1.0f - fConst16);
		fConst40 = std::exp(-(12.5f / fConst0));
		fConst41 = std::exp(-(5e+02f / fConst0));
		fConst42 = (fConst34 - fConst36) / fConst33 + 1.0f;
		fConst43 = 597.49066f / fConst35;
		fConst44 = (fConst34 + fConst43) / fConst33 + 1.0f;
		fConst45 = (fConst34 - fConst43) / fConst33 + 1.0f;
		fConst46 = 1.0f / std::tan(18849.557f / fConst0);
		fConst47 = 1.0f / (fConst46 + 1.0f);
		fConst48 = 1.0f - fConst46;
		iConst49 = std::min<int>(4096, std::max<int>(0, static_cast<int>(0.011f * fConst0)));
		fConst50 = std::tan(5654.8667f / fConst0);
		fConst51 = 1.0f / fConst50;
		fConst52 = fConst0 * std::sin(11309.733f / fConst0);
		fConst53 = 5654.8667f / fConst52;
		fConst54 = 1.0f / ((fConst51 + fConst53) / fConst50 + 1.0f);
		fConst55 = 2.0f * (1.0f - 1.0f / mydsp_faustpower2_f(fConst50));
		fConst56 = std::tan(21991.148f / fConst0);
		fConst57 = 1.0f / fConst56;
		fConst58 = 1.0f / ((fConst57 + 1.4142135f) / fConst56 + 1.0f);
		fConst59 = (fConst57 + -1.4142135f) / fConst56 + 1.0f;
		fConst60 = 2.0f * (1.0f - 1.0f / mydsp_faustpower2_f(fConst56));
		fConst61 = (fConst51 - fConst53) / fConst50 + 1.0f;
		fConst62 = 8962.359f / fConst52;
		fConst63 = (fConst51 + fConst62) / fConst50 + 1.0f;
		fConst64 = (fConst51 - fConst62) / fConst50 + 1.0f;
		fConst65 = 1.0f / std::tan(628.31854f / fConst0);
		fConst66 = 1.0f / (fConst65 + 1.0f);
		fConst67 = 1.0f - fConst65;
		fConst68 = std::floor(0.219991f * fConst0 + 0.5f);
		fConst69 = fConst68 / fConst0;
		fConst70 = std::exp(-(8.634694f * fConst69));
		fConst71 = std::cos(37699.113f / fConst0);
		fConst72 = mydsp_faustpower2_f(fConst70);
		fConst73 = 1.0f - fConst71 * fConst72;
		fConst74 = 1.0f - fConst72;
		fConst75 = std::sqrt(std::max<float>(0.0f, mydsp_faustpower2_f(fConst73) / mydsp_faustpower2_f(fConst74) + -1.0f));
		fConst76 = fConst73 / fConst74;
		fConst77 = fConst70 * (fConst75 + (1.0f - fConst76));
		fConst78 = std::exp(-(6.9077554f * fConst69)) / fConst70 + -1.0f;
		fConst79 = fConst76 - fConst75;
		iConst80 = std::min<int>(4096, std::max<int>(0, static_cast<int>(0.017f * fConst0)));
		iConst81 = static_cast<int>(std::min<float>(8192.0f, std::max<float>(0.0f, 0.02f * fConst0)));
		fConst82 = std::floor(0.019123f * fConst0 + 0.5f);
		iConst83 = static_cast<int>(std::min<float>(65536.0f, std::max<float>(0.0f, fConst68 - fConst82)));
		fConst84 = std::floor(0.256891f * fConst0 + 0.5f);
		fConst85 = fConst84 / fConst0;
		fConst86 = std::exp(-(8.634694f * fConst85));
		fConst87 = mydsp_faustpower2_f(fConst86);
		fConst88 = 1.0f - fConst71 * fConst87;
		fConst89 = 1.0f - fConst87;
		fConst90 = std::sqrt(std::max<float>(0.0f, mydsp_faustpower2_f(fConst88) / mydsp_faustpower2_f(fConst89) + -1.0f));
		fConst91 = fConst88 / fConst89;
		fConst92 = fConst86 * (fConst90 + (1.0f - fConst91));
		fConst93 = std::exp(-(6.9077554f * fConst85)) / fConst86 + -1.0f;
		fConst94 = fConst91 - fConst90;
		fConst95 = std::floor(0.027333f * fConst0 + 0.5f);
		iConst96 = static_cast<int>(std::min<float>(65536.0f, std::max<float>(0.0f, fConst84 - fConst95)));
		fConst97 = std::floor(0.153129f * fConst0 + 0.5f);
		fConst98 = fConst97 / fConst0;
		fConst99 = std::exp(-(8.634694f * fConst98));
		fConst100 = mydsp_faustpower2_f(fConst99);
		fConst101 = 1.0f - fConst71 * fConst100;
		fConst102 = 1.0f - fConst100;
		fConst103 = std::sqrt(std::max<float>(0.0f, mydsp_faustpower2_f(fConst101) / mydsp_faustpower2_f(fConst102) + -1.0f));
		fConst104 = fConst101 / fConst102;
		fConst105 = fConst99 * (fConst103 + (1.0f - fConst104));
		fConst106 = std::exp(-(6.9077554f * fConst98)) / fConst99 + -1.0f;
		fConst107 = fConst104 - fConst103;
		fConst108 = std::floor(0.192303f * fConst0 + 0.5f);
		fConst109 = fConst108 / fConst0;
		fConst110 = std::exp(-(8.634694f * fConst109));
		fConst111 = mydsp_faustpower2_f(fConst110);
		fConst112 = 1.0f - fConst71 * fConst111;
		fConst113 = 1.0f - fConst111;
		fConst114 = std::sqrt(std::max<float>(0.0f, mydsp_faustpower2_f(fConst112) / mydsp_faustpower2_f(fConst113) + -1.0f));
		fConst115 = fConst112 / fConst113;
		fConst116 = fConst110 * (fConst114 + (1.0f - fConst115));
		fConst117 = std::exp(-(6.9077554f * fConst109)) / fConst110 + -1.0f;
		fConst118 = fConst115 - fConst114;
		fConst119 = std::floor(0.125f * fConst0 + 0.5f);
		fConst120 = fConst119 / fConst0;
		fConst121 = std::exp(-(8.634694f * fConst120));
		fConst122 = mydsp_faustpower2_f(fConst121);
		fConst123 = 1.0f - fConst71 * fConst122;
		fConst124 = 1.0f - fConst122;
		fConst125 = std::sqrt(std::max<float>(0.0f, mydsp_faustpower2_f(fConst123) / mydsp_faustpower2_f(fConst124) + -1.0f));
		fConst126 = fConst123 / fConst124;
		fConst127 = fConst121 * (fConst125 + (1.0f - fConst126));
		fConst128 = std::exp(-(6.9077554f * fConst120)) / fConst121 + -1.0f;
		fConst129 = fConst126 - fConst125;
		iConst130 = static_cast<int>(std::min<float>(4096.0f, std::max<float>(0.0f, fConst82 + -1.0f)));
		fConst131 = std::floor(0.013458f * fConst0 + 0.5f);
		iConst132 = static_cast<int>(std::min<float>(32768.0f, std::max<float>(0.0f, fConst119 - fConst131)));
		iConst133 = static_cast<int>(std::min<float>(4096.0f, std::max<float>(0.0f, fConst131 + -1.0f)));
		fConst134 = std::floor(0.029291f * fConst0 + 0.5f);
		iConst135 = static_cast<int>(std::min<float>(32768.0f, std::max<float>(0.0f, fConst108 - fConst134)));
		fConst136 = std::floor(0.020346f * fConst0 + 0.5f);
		iConst137 = static_cast<int>(std::min<float>(32768.0f, std::max<float>(0.0f, fConst97 - fConst136)));
		fConst138 = std::floor(0.210389f * fConst0 + 0.5f);
		fConst139 = fConst138 / fConst0;
		fConst140 = std::exp(-(8.634694f * fConst139));
		fConst141 = mydsp_faustpower2_f(fConst140);
		fConst142 = 1.0f - fConst71 * fConst141;
		fConst143 = 1.0f - fConst141;
		fConst144 = std::sqrt(std::max<float>(0.0f, mydsp_faustpower2_f(fConst142) / mydsp_faustpower2_f(fConst143) + -1.0f));
		fConst145 = fConst142 / fConst143;
		fConst146 = fConst140 * (fConst144 + (1.0f - fConst145));
		fConst147 = std::exp(-(6.9077554f * fConst139)) / fConst140 + -1.0f;
		fConst148 = fConst145 - fConst144;
		fConst149 = std::floor(0.127837f * fConst0 + 0.5f);
		fConst150 = fConst149 / fConst0;
		fConst151 = std::exp(-(8.634694f * fConst150));
		fConst152 = mydsp_faustpower2_f(fConst151);
		fConst153 = 1.0f - fConst71 * fConst152;
		fConst154 = 1.0f - fConst152;
		fConst155 = std::sqrt(std::max<float>(0.0f, mydsp_faustpower2_f(fConst153) / mydsp_faustpower2_f(fConst154) + -1.0f));
		fConst156 = fConst153 / fConst154;
		fConst157 = fConst151 * (fConst155 + (1.0f - fConst156));
		fConst158 = std::exp(-(6.9077554f * fConst150)) / fConst151 + -1.0f;
		fConst159 = fConst156 - fConst155;
		iConst160 = static_cast<int>(std::min<float>(8192.0f, std::max<float>(0.0f, fConst95 + -1.0f)));
		iConst161 = static_cast<int>(std::min<float>(4096.0f, std::max<float>(0.0f, fConst136 + -1.0f)));
		fConst162 = std::floor(0.031604f * fConst0 + 0.5f);
		iConst163 = static_cast<int>(std::min<float>(32768.0f, std::max<float>(0.0f, fConst149 - fConst162)));
		fConst164 = std::floor(0.024421f * fConst0 + 0.5f);
		iConst165 = static_cast<int>(std::min<float>(65536.0f, std::max<float>(0.0f, fConst138 - fConst164)));
		fConst166 = std::floor(0.174713f * fConst0 + 0.5f);
		fConst167 = fConst166 / fConst0;
		fConst168 = std::exp(-(8.634694f * fConst167));
		fConst169 = mydsp_faustpower2_f(fConst168);
		fConst170 = 1.0f - fConst71 * fConst169;
		fConst171 = 1.0f - fConst169;
		fConst172 = std::sqrt(std::max<float>(0.0f, mydsp_faustpower2_f(fConst170) / mydsp_faustpower2_f(fConst171) + -1.0f));
		fConst173 = fConst170 / fConst171;
		fConst174 = fConst168 * (fConst172 + (1.0f - fConst173));
		fConst175 = std::exp(-(6.9077554f * fConst167)) / fConst168 + -1.0f;
		fConst176 = fConst173 - fConst172;
		iConst177 = static_cast<int>(std::min<float>(8192.0f, std::max<float>(0.0f, fConst134 + -1.0f)));
		fConst178 = std::floor(0.022904f * fConst0 + 0.5f);
		iConst179 = static_cast<int>(std::min<float>(32768.0f, std::max<float>(0.0f, fConst166 - fConst178)));
		iConst180 = static_cast<int>(std::min<float>(8192.0f, std::max<float>(0.0f, fConst178 + -1.0f)));
		iConst181 = static_cast<int>(std::min<float>(8192.0f, std::max<float>(0.0f, fConst164 + -1.0f)));
		iConst182 = static_cast<int>(std::min<float>(8192.0f, std::max<float>(0.0f, fConst162 + -1.0f)));
		iConst183 = faust_wrap_add(std::min<int>(131072, std::max<int>(0, static_cast<int>(0.375f * fConst0))), 1);
		fConst184 = 1.0f / std::tan(12566.371f / fConst0);
		fConst185 = 1.0f / (fConst184 + 1.0f);
		fConst186 = 1.0f - fConst184;
		fConst187 = 1.0f / (fConst6 + 1.0f);
		fConst188 = 1.0f - fConst6;
		fConst189 = std::exp(-(4.0f / fConst0));
		fConst190 = std::exp(-(2e+02f / fConst0));
	}
	
	virtual void instanceResetUserInterface() {
		fEntry0 = static_cast<FAUSTFLOAT>(0.5f);
		fEntry1 = static_cast<FAUSTFLOAT>(6.5e+03f);
		fEntry2 = static_cast<FAUSTFLOAT>(4e+02f);
		fEntry3 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry4 = static_cast<FAUSTFLOAT>(8e+01f);
		fEntry5 = static_cast<FAUSTFLOAT>(1.0f);
		fEntry6 = static_cast<FAUSTFLOAT>(-2e+01f);
		fEntry7 = static_cast<FAUSTFLOAT>(1.0f);
		fEntry8 = static_cast<FAUSTFLOAT>(1.0f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 3; l0 = faust_wrap_add(l0, 1)) {
			fRec5[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 3; l1 = faust_wrap_add(l1, 1)) {
			fRec4[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 3; l4 = faust_wrap_add(l4, 1)) {
			fRec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec7[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 3; l6 = faust_wrap_add(l6, 1)) {
			fRec6[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec8[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fRec10[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fRec9[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fRec12[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec11[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 3; l12 = faust_wrap_add(l12, 1)) {
			fRec1[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fVec1[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec0[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec13[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fVec2[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fRec17[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec16[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 3; l19 = faust_wrap_add(l19, 1)) {
			fRec15[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fVec3[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fRec14[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			fVec4[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fRec18[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fRec19[l24] = 0.0f;
		}
		IOTA0 = 0;
		for (int l25 = 0; l25 < 4096; l25 = faust_wrap_add(l25, 1)) {
			fVec5[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fVec6[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 3; l27 = faust_wrap_add(l27, 1)) {
			fRec21[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 3; l28 = faust_wrap_add(l28, 1)) {
			fRec20[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 4096; l29 = faust_wrap_add(l29, 1)) {
			fVec7[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = faust_wrap_add(l30, 1)) {
			fRec22[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			fRec23[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = faust_wrap_add(l32, 1)) {
			fRec24[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = faust_wrap_add(l33, 1)) {
			fRec25[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = faust_wrap_add(l34, 1)) {
			fRec26[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 4096; l35 = faust_wrap_add(l35, 1)) {
			fVec8[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 65536; l36 = faust_wrap_add(l36, 1)) {
			fVec9[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = faust_wrap_add(l37, 1)) {
			fRec28[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = faust_wrap_add(l38, 1)) {
			fRec29[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = faust_wrap_add(l39, 1)) {
			fRec30[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = faust_wrap_add(l40, 1)) {
			fRec31[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = faust_wrap_add(l41, 1)) {
			fRec32[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 65536; l42 = faust_wrap_add(l42, 1)) {
			fVec10[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = faust_wrap_add(l43, 1)) {
			fRec34[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = faust_wrap_add(l44, 1)) {
			fRec35[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = faust_wrap_add(l45, 1)) {
			fRec36[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 4096; l46 = faust_wrap_add(l46, 1)) {
			fVec11[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = faust_wrap_add(l47, 1)) {
			fRec37[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 32768; l48 = faust_wrap_add(l48, 1)) {
			fVec12[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 4096; l49 = faust_wrap_add(l49, 1)) {
			fVec13[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = faust_wrap_add(l50, 1)) {
			fRec38[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 65536; l51 = faust_wrap_add(l51, 1)) {
			fVec14[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 8192; l52 = faust_wrap_add(l52, 1)) {
			fVec15[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 32768; l53 = faust_wrap_add(l53, 1)) {
			fVec16[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 4096; l54 = faust_wrap_add(l54, 1)) {
			fVec17[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = faust_wrap_add(l55, 1)) {
			fRec42[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = faust_wrap_add(l56, 1)) {
			fRec43[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 8192; l57 = faust_wrap_add(l57, 1)) {
			fVec18[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = faust_wrap_add(l58, 1)) {
			fRec44[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = faust_wrap_add(l59, 1)) {
			fRec45[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 32768; l60 = faust_wrap_add(l60, 1)) {
			fVec19[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 8192; l61 = faust_wrap_add(l61, 1)) {
			fVec20[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 65536; l62 = faust_wrap_add(l62, 1)) {
			fVec21[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 8192; l63 = faust_wrap_add(l63, 1)) {
			fVec22[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = faust_wrap_add(l64, 1)) {
			fRec48[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = faust_wrap_add(l65, 1)) {
			fRec49[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 65536; l66 = faust_wrap_add(l66, 1)) {
			fVec23[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 8192; l67 = faust_wrap_add(l67, 1)) {
			fVec24[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = faust_wrap_add(l68, 1)) {
			fRec50[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = faust_wrap_add(l69, 1)) {
			fRec52[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = faust_wrap_add(l70, 1)) {
			fRec53[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 3; l71 = faust_wrap_add(l71, 1)) {
			fRec54[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 3; l72 = faust_wrap_add(l72, 1)) {
			fRec55[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 3; l73 = faust_wrap_add(l73, 1)) {
			fRec56[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 3; l74 = faust_wrap_add(l74, 1)) {
			fRec57[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 3; l75 = faust_wrap_add(l75, 1)) {
			fRec58[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 3; l76 = faust_wrap_add(l76, 1)) {
			fRec59[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 3; l77 = faust_wrap_add(l77, 1)) {
			fRec60[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 3; l78 = faust_wrap_add(l78, 1)) {
			fRec61[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = faust_wrap_add(l79, 1)) {
			fRec64[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = faust_wrap_add(l80, 1)) {
			fRec63[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 131072; l81 = faust_wrap_add(l81, 1)) {
			fRec62[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = faust_wrap_add(l82, 1)) {
			fRec65[l82] = 0.0f;
		}
	}
	
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	
	virtual mydsp* clone() {
		return new mydsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("chain");
		ui_interface->addNumEntry("crush", &fEntry7, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("deess", &fEntry5, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("dirt", &fEntry0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.05f));
		ui_interface->addNumEntry("hpf", &fEntry4, FAUSTFLOAT(8e+01f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("level", &fEntry6, FAUSTFLOAT(-2e+01f), FAUSTFLOAT(-7e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.1f));
		ui_interface->addNumEntry("res_cut", &fEntry3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.1f));
		ui_interface->addNumEntry("res_freq", &fEntry2, FAUSTFLOAT(4e+02f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("sib_freq", &fEntry1, FAUSTFLOAT(6.5e+03f), FAUSTFLOAT(3e+03f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("space", &fEntry8, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* input2 = inputs[2];
		FAUSTFLOAT* input3 = inputs[3];
		FAUSTFLOAT* input4 = inputs[4];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = static_cast<float>(fEntry0);
		float fSlow1 = fSlow0 + 0.8f;
		float fSlow2 = 1.0f / fSlow1;
		float fSlow3 = std::tan(fConst12 * static_cast<float>(fEntry1));
		float fSlow4 = 1.0f / fSlow3;
		float fSlow5 = (fSlow4 + 1.0f) / fSlow3 + 1.0f;
		float fSlow6 = 1.0f / fSlow5;
		float fSlow7 = 1.0f / (fSlow4 + 1.0f);
		float fSlow8 = 1.0f - fSlow4;
		float fSlow9 = static_cast<float>(fEntry2);
		float fSlow10 = std::tan(fConst13 * fSlow9);
		float fSlow11 = 1.0f / fSlow10;
		float fSlow12 = static_cast<float>(fEntry3);
		int iSlow13 = -fSlow12 > 0.0f;
		float fSlow14 = std::sin(fConst15 * fSlow9);
		float fSlow15 = fConst14 * (fSlow9 * std::pow(1e+01f, 0.05f * std::fabs(-fSlow12)) / fSlow14);
		float fSlow16 = fConst14 * (fSlow9 / fSlow14);
		float fSlow17 = ((iSlow13) ? fSlow16 : fSlow15);
		float fSlow18 = 1.0f / ((fSlow11 + fSlow17) / fSlow10 + 1.0f);
		float fSlow19 = 2.0f * (1.0f - 1.0f / mydsp_faustpower2_f(fSlow10));
		float fSlow20 = std::tan(fConst13 * static_cast<float>(fEntry4));
		float fSlow21 = mydsp_faustpower2_f(fSlow20);
		float fSlow22 = 1.0f / fSlow20;
		float fSlow23 = (fSlow22 + 1.4142135f) / fSlow20 + 1.0f;
		float fSlow24 = 1.0f / (fSlow21 * fSlow23);
		float fSlow25 = 1.0f / fSlow23;
		float fSlow26 = (fSlow22 + -1.4142135f) / fSlow20 + 1.0f;
		float fSlow27 = 2.0f * (1.0f - 1.0f / fSlow21);
		float fSlow28 = (fSlow11 - fSlow17) / fSlow10 + 1.0f;
		float fSlow29 = ((iSlow13) ? fSlow15 : fSlow16);
		float fSlow30 = (fSlow11 + fSlow29) / fSlow10 + 1.0f;
		float fSlow31 = (fSlow11 - fSlow29) / fSlow10 + 1.0f;
		float fSlow32 = (fSlow4 + -1.0f) / fSlow3 + 1.0f;
		float fSlow33 = mydsp_faustpower2_f(fSlow3);
		float fSlow34 = 1.0f / fSlow33;
		float fSlow35 = 2.0f * (1.0f - fSlow34);
		float fSlow36 = 0.05f * static_cast<float>(fEntry5);
		float fSlow37 = 1.0f / (fSlow33 * fSlow5);
		float fSlow38 = static_cast<float>(fEntry6);
		float fSlow39 = fSlow38 + -15.0f;
		float fSlow40 = fSlow38 + -9.0f;
		float fSlow41 = 12.0f - fSlow38;
		float fSlow42 = 15.0f - fSlow38;
		float fSlow43 = -4.0f - fSlow38;
		float fSlow44 = 3.0f - fSlow38;
		float fSlow45 = 0.35f * static_cast<float>(fEntry7);
		float fSlow46 = 14.0f - fSlow38;
		float fSlow47 = std::pow(1e+01f, 0.05f * (fSlow38 + 6.0f));
		float fSlow48 = 0.9f * fSlow47;
		float fSlow49 = 3.0f * (fSlow0 / fSlow47);
		float fSlow50 = static_cast<float>(fEntry8);
		float fSlow51 = 1.0f / std::pow(1e+01f, 0.05f * fSlow38);
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			fRec5[0] = static_cast<float>(input0[i0]) - fSlow25 * (fSlow26 * fRec5[2] + fSlow27 * fRec5[1]);
			float fTemp0 = fSlow19 * fRec4[1];
			fRec4[0] = fSlow24 * (fRec5[2] + (fRec5[0] - 2.0f * fRec5[1])) - fSlow18 * (fSlow28 * fRec4[2] + fTemp0);
			float fTemp1 = fSlow18 * (fTemp0 + fSlow30 * fRec4[0] + fSlow31 * fRec4[2]);
			fVec0[0] = fTemp1;
			fRec3[0] = -(fSlow7 * (fSlow8 * fRec3[1] - (fTemp1 + fVec0[1])));
			fRec2[0] = fRec3[0] - fSlow6 * (fSlow32 * fRec2[2] + fSlow35 * fRec2[1]);
			fRec7[0] = -(fSlow7 * (fSlow8 * fRec7[1] - fSlow4 * (fTemp1 - fVec0[1])));
			fRec6[0] = fRec7[0] - fSlow6 * (fSlow32 * fRec6[2] + fSlow35 * fRec6[1]);
			float fTemp2 = fRec6[2] + (fRec6[0] - 2.0f * fRec6[1]);
			float fTemp3 = 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::fabs(fSlow37 * fTemp2)));
			int iTemp4 = (fTemp3 > fSlow39) + (fTemp3 > fSlow40);
			float fTemp5 = std::max<float>(0.0f, ((iTemp4 == 0) ? 0.0f : ((iTemp4 == 1) ? 0.083333336f * mydsp_faustpower2_f(fSlow42 + fTemp3) : fSlow41 + fTemp3)));
			float fTemp6 = ((-(0.75f * fTemp5) > fRec8[1]) ? fConst17 : fConst16);
			fRec8[0] = fRec8[1] * fTemp6 - 0.75f * fTemp5 * (1.0f - fTemp6);
			float fTemp7 = fRec2[2] + fRec2[0] + 2.0f * fRec2[1] + fSlow34 * fTemp2 * std::pow(1e+01f, fSlow36 * std::max<float>(-1e+01f, fRec8[0]));
			float fTemp8 = std::fabs(fSlow6 * fTemp7);
			float fTemp9 = ((fTemp8 > fRec10[1]) ? fConst20 : fConst17);
			fRec10[0] = fTemp8 * (1.0f - fTemp9) + fRec10[1] * fTemp9;
			fRec9[0] = fConst18 * fRec9[1] - fConst19 * std::max<float>(fSlow43 + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec10[0])), 0.0f);
			float fTemp10 = fTemp7 * std::pow(1e+01f, 0.05f * fRec9[0]);
			float fTemp11 = std::fabs(fSlow6 * fTemp10);
			float fTemp12 = ((fTemp11 > fRec12[1]) ? fConst24 : fConst23);
			fRec12[0] = fTemp11 * (1.0f - fTemp12) + fRec12[1] * fTemp12;
			fRec11[0] = fConst21 * fRec11[1] - fConst22 * std::max<float>(fSlow44 + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec12[0])), 0.0f);
			float fTemp13 = fConst11 * fRec1[1];
			fRec1[0] = fSlow6 * fTemp10 * std::pow(1e+01f, 0.05f * fRec11[0]) - fConst25 * (fConst26 * fRec1[2] + fTemp13);
			float fTemp14 = fTemp13 + fConst28 * fRec1[0] + fConst29 * fRec1[2];
			fVec1[0] = fTemp14;
			fRec0[0] = -(fConst3 * (fConst4 * fRec0[1] - fConst10 * (fTemp14 - fVec1[1])));
			fRec13[0] = -(fConst3 * (fConst4 * fRec13[1] - fConst25 * (fTemp14 + fVec1[1])));
			float fTemp15 = fSlow1 * (1.4125376f * fRec0[0] + fRec13[0]);
			fVec2[0] = fTemp15;
			float fTemp16 = fTemp15 - fVec2[1];
			float fTemp17 = ((std::fabs(fTemp16) <= 0.001f) ? tanhf(0.5f * (fTemp15 + fVec2[1])) : (std::log(std::min<float>(3.4028235e+38f, coshf(fTemp15))) - std::log(std::min<float>(3.4028235e+38f, coshf(fVec2[1])))) / fTemp16);
			float fTemp18 = fSlow2 * fTemp17;
			float fTemp19 = std::fabs(fTemp18);
			float fTemp20 = ((fTemp19 > fRec17[1]) ? fConst41 : fConst40);
			fRec17[0] = fTemp19 * (1.0f - fTemp20) + fRec17[1] * fTemp20;
			fRec16[0] = fConst16 * fRec16[1] - fConst39 * std::max<float>(fSlow46 + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec17[0])), 0.0f);
			float fTemp21 = fConst38 * fRec15[1];
			fRec15[0] = fSlow2 * fTemp17 * std::pow(1e+01f, 0.05f * fRec16[0]) - fConst37 * (fConst42 * fRec15[2] + fTemp21);
			float fTemp22 = fTemp21 + fConst44 * fRec15[0] + fConst45 * fRec15[2];
			fVec3[0] = fTemp22;
			fRec14[0] = -(fConst31 * (fConst32 * fRec14[1] - fConst37 * (fTemp22 + fVec3[1])));
			float fTemp23 = fTemp18 + fSlow45 * fRec14[0];
			fVec4[0] = fTemp23;
			float fTemp24 = static_cast<float>(input1[i0]) * fTemp23;
			float fTemp25 = static_cast<float>(input2[i0]);
			float fTemp26 = fTemp23 - fVec4[1];
			fRec18[0] = -(fConst47 * (fConst48 * fRec18[1] - fConst46 * fTemp26));
			fRec19[0] = -(fConst47 * (fConst48 * fRec19[1] - (fTemp23 + fVec4[1])));
			float fTemp27 = 1.4125376f * fRec18[0] + fRec19[0];
			fVec5[IOTA0 & 4095] = fTemp27;
			float fTemp28 = 0.8f * fTemp27;
			float fTemp29 = fSlow49 * fTemp23;
			fVec6[0] = fTemp29;
			float fTemp30 = fTemp29 - fVec6[1];
			fRec21[0] = fSlow48 * ((std::fabs(fTemp30) <= 0.001f) ? tanhf(0.5f * (fTemp29 + fVec6[1])) : (std::log(std::min<float>(3.4028235e+38f, coshf(fTemp29))) - std::log(std::min<float>(3.4028235e+38f, coshf(fVec6[1])))) / fTemp30) - fConst58 * (fConst59 * fRec21[2] + fConst60 * fRec21[1]);
			float fTemp31 = fConst55 * fRec20[1];
			fRec20[0] = fConst58 * (fRec21[2] + fRec21[0] + 2.0f * fRec21[1]) - fConst54 * (fConst61 * fRec20[2] + fTemp31);
			float fTemp32 = fConst54 * static_cast<float>(input3[i0]) * (fTemp31 + fConst63 * fRec20[0] + fConst64 * fRec20[2]);
			float fTemp33 = fTemp24 + fTemp25 * (fTemp28 + 0.45f * fVec5[(faust_wrap_sub(IOTA0, iConst49)) & 4095]) + fTemp32;
			fVec7[IOTA0 & 4095] = fTemp33;
			float fTemp34 = static_cast<float>(input4[i0]);
			fRec22[0] = -(fConst66 * (fConst67 * fRec22[1] - (fRec56[1] + fRec56[2])));
			fRec23[0] = -(fConst66 * (fConst67 * fRec23[1] - (fRec60[1] + fRec60[2])));
			fRec24[0] = -(fConst66 * (fConst67 * fRec24[1] - (fRec54[1] + fRec54[2])));
			fRec25[0] = -(fConst66 * (fConst67 * fRec25[1] - (fRec59[1] + fRec59[2])));
			fRec26[0] = fConst77 * (fRec59[1] + fConst78 * fRec25[0]) + fConst79 * fRec26[1];
			float fTemp35 = fTemp25 * (fTemp28 + 0.45f * fVec5[(faust_wrap_sub(IOTA0, iConst80)) & 4095]) + fTemp24 + fTemp32;
			fVec8[IOTA0 & 4095] = fTemp35;
			float fTemp36 = 0.06f * fVec8[(faust_wrap_sub(IOTA0, iConst81)) & 4095];
			fVec9[IOTA0 & 65535] = 1e-20f + 0.35355338f * fRec26[0];
			float fTemp37 = 0.6f * fRec37[1] + fVec9[(faust_wrap_sub(IOTA0, iConst83)) & 65535];
			float fRec27 = 0.6f * (fTemp36 - fTemp37);
			fRec28[0] = -(fConst66 * (fConst67 * fRec28[1] - (fRec55[1] + fRec55[2])));
			fRec29[0] = -(fConst66 * (fConst67 * fRec29[1] - (fRec58[1] + fRec58[2])));
			fRec30[0] = fConst92 * (fRec56[1] + fConst93 * fRec22[0]) + fConst94 * fRec30[1];
			fRec31[0] = -(fConst66 * (fConst67 * fRec31[1] - (fRec57[1] + fRec57[2])));
			fRec32[0] = -(fConst66 * (fConst67 * fRec32[1] - (fRec61[1] + fRec61[2])));
			fVec10[IOTA0 & 65535] = 1e-20f + 0.35355338f * fRec30[0];
			float fTemp38 = 0.6f * fRec44[1] + fVec10[(faust_wrap_sub(IOTA0, iConst96)) & 65535];
			float fRec33 = 0.6f * (fTemp36 - fTemp38);
			fRec34[0] = fConst105 * (fRec54[1] + fConst106 * fRec24[0]) + fConst107 * fRec34[1];
			fRec35[0] = fConst116 * (fRec60[1] + fConst117 * fRec23[0]) + fConst118 * fRec35[1];
			fRec36[0] = fConst127 * (fRec58[1] + fConst128 * fRec29[0]) + fConst129 * fRec36[1];
			fVec11[IOTA0 & 4095] = fTemp37 - fTemp36;
			fRec37[0] = fVec11[(faust_wrap_sub(IOTA0, iConst130)) & 4095];
			fVec12[IOTA0 & 32767] = 1e-20f + 0.35355338f * fRec36[0];
			float fTemp39 = 0.06f * fVec7[(faust_wrap_sub(IOTA0, iConst81)) & 4095];
			float fTemp40 = fVec12[(faust_wrap_sub(IOTA0, iConst132)) & 32767] - (0.6f * fRec38[1] + fTemp39);
			fVec13[IOTA0 & 4095] = fTemp40;
			fRec38[0] = fVec13[(faust_wrap_sub(IOTA0, iConst133)) & 4095];
			fVec14[IOTA0 & 65535] = 1e-20f + 0.35355338f * fRec35[0];
			float fTemp41 = fVec14[(faust_wrap_sub(IOTA0, iConst135)) & 65535] + fTemp36 + 0.6f * fRec49[1];
			fVec15[IOTA0 & 8191] = fTemp41;
			float fRec39 = -(0.6f * fTemp41);
			fVec16[IOTA0 & 32767] = 1e-20f + 0.35355338f * fRec34[0];
			float fTemp42 = fTemp39 + fVec16[(faust_wrap_sub(IOTA0, iConst137)) & 32767] - 0.6f * fRec45[1];
			fVec17[IOTA0 & 4095] = fTemp42;
			float fRec40 = 0.6f * fTemp42;
			float fRec41 = 0.6f * fTemp40;
			fRec42[0] = fConst146 * (fRec55[1] + fConst147 * fRec28[0]) + fConst148 * fRec42[1];
			fRec43[0] = fConst157 * (fRec57[1] + fConst158 * fRec31[0]) + fConst159 * fRec43[1];
			fVec18[IOTA0 & 8191] = fTemp38 - fTemp36;
			fRec44[0] = fVec18[(faust_wrap_sub(IOTA0, iConst160)) & 8191];
			fRec45[0] = fVec17[(faust_wrap_sub(IOTA0, iConst161)) & 4095];
			fVec19[IOTA0 & 32767] = 1e-20f + 0.35355338f * fRec43[0];
			float fTemp43 = fVec19[(faust_wrap_sub(IOTA0, iConst163)) & 32767] - (fTemp39 + 0.6f * fRec53[1]);
			fVec20[IOTA0 & 8191] = fTemp43;
			float fRec46 = 0.6f * fTemp43;
			fVec21[IOTA0 & 65535] = 1e-20f + 0.35355338f * fRec42[0];
			float fTemp44 = fVec21[(faust_wrap_sub(IOTA0, iConst165)) & 65535] + fTemp36 + 0.6f * fRec52[1];
			fVec22[IOTA0 & 8191] = fTemp44;
			float fRec47 = -(0.6f * fTemp44);
			fRec48[0] = fConst174 * (fRec61[1] + fConst175 * fRec32[0]) + fConst176 * fRec48[1];
			fRec49[0] = fVec15[(faust_wrap_sub(IOTA0, iConst177)) & 8191];
			fVec23[IOTA0 & 65535] = 1e-20f + 0.35355338f * fRec48[0];
			float fTemp45 = fTemp39 + fVec23[(faust_wrap_sub(IOTA0, iConst179)) & 65535] - 0.6f * fRec50[1];
			fVec24[IOTA0 & 8191] = fTemp45;
			fRec50[0] = fVec24[(faust_wrap_sub(IOTA0, iConst180)) & 8191];
			float fRec51 = 0.6f * fTemp45;
			fRec52[0] = fVec22[(faust_wrap_sub(IOTA0, iConst181)) & 8191];
			fRec53[0] = fVec20[(faust_wrap_sub(IOTA0, iConst182)) & 8191];
			float fTemp46 = fRec37[1] + fRec44[1];
			float fTemp47 = fRec38[1] + fTemp46;
			fRec54[0] = fRec27 + fRec33 + fRec39 + fRec47 + fRec41 + fRec46 + fRec51 + fRec40 + fRec50[1] + fRec52[1] + fRec53[1] + fRec45[1] + fRec49[1] + fTemp47;
			fRec55[0] = fRec41 + fRec46 + fRec51 + fRec40 + fRec50[1] + fRec53[1] + fRec38[1] + fRec45[1] - (fRec27 + fRec33 + fRec39 + fRec47 + fRec52[1] + fRec49[1] + fTemp46);
			fRec56[0] = fRec27 + fRec33 + fRec51 + fRec40 + fRec50[1] + fRec45[1] + fTemp46 - (fRec39 + fRec47 + fRec41 + fRec46 + fRec52[1] + fRec53[1] + fRec38[1] + fRec49[1]);
			fRec57[0] = fRec39 + fRec47 + fRec51 + fRec40 + fRec50[1] + fRec52[1] + fRec49[1] + fRec45[1] - (fRec27 + fRec33 + fRec41 + fRec46 + fRec53[1] + fTemp47);
			float fTemp48 = fRec37[1] + fRec38[1];
			fRec58[0] = fRec27 + fRec47 + fRec41 + fRec40 + fRec52[1] + fRec45[1] + fTemp48 - (fRec33 + fRec39 + fRec46 + fRec51 + fRec50[1] + fRec53[1] + fRec44[1] + fRec49[1]);
			float fTemp49 = fRec44[1] + fRec38[1];
			fRec59[0] = fRec33 + fRec39 + fRec41 + fRec40 + fRec45[1] + fRec49[1] + fTemp49 - (fRec27 + fRec47 + fRec46 + fRec51 + fRec50[1] + fRec52[1] + fRec37[1] + fRec53[1]);
			fRec60[0] = fRec27 + fRec39 + fRec46 + fRec40 + fRec53[1] + fRec45[1] + fRec37[1] + fRec49[1] - (fRec33 + fRec47 + fRec41 + fRec51 + fRec50[1] + fRec52[1] + fTemp49);
			fRec61[0] = fRec33 + fRec47 + fRec46 + fRec40 + fRec52[1] + fRec53[1] + fRec44[1] + fRec45[1] - (fRec27 + fRec39 + fRec41 + fRec51 + fRec50[1] + fRec49[1] + fTemp48);
			fRec64[0] = -(fConst187 * (fConst188 * fRec64[1] - fConst6 * fTemp26));
			fRec63[0] = -(fConst185 * (fConst186 * fRec63[1] - (fRec64[1] + fRec64[0])));
			fRec62[IOTA0 & 131071] = 0.35f * fRec62[(faust_wrap_sub(IOTA0, iConst183)) & 131071] + fRec63[0];
			float fTemp50 = std::fabs(fTemp23);
			float fTemp51 = ((fTemp50 > fRec65[1]) ? fConst190 : fConst189);
			fRec65[0] = fTemp50 * (1.0f - fTemp51) + fRec65[1] * fTemp51;
			float fTemp52 = fRec62[IOTA0 & 131071] * (1.0f - std::min<float>(0.85f, fSlow51 * fRec65[0])) * (0.17f * fTemp25 + 0.08f);
			output0[i0] = static_cast<FAUSTFLOAT>(fTemp33 + fSlow50 * fTemp34 * (0.1295f * (fRec55[0] + fRec57[0]) + fTemp52));
			output1[i0] = static_cast<FAUSTFLOAT>(fTemp35 + fSlow50 * fTemp34 * (fTemp52 + 0.1295f * (fRec55[0] - fRec57[0])));
			fRec5[2] = fRec5[1];
			fRec5[1] = fRec5[0];
			fRec4[2] = fRec4[1];
			fRec4[1] = fRec4[0];
			fVec0[1] = fVec0[0];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec7[1] = fRec7[0];
			fRec6[2] = fRec6[1];
			fRec6[1] = fRec6[0];
			fRec8[1] = fRec8[0];
			fRec10[1] = fRec10[0];
			fRec9[1] = fRec9[0];
			fRec12[1] = fRec12[0];
			fRec11[1] = fRec11[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fVec1[1] = fVec1[0];
			fRec0[1] = fRec0[0];
			fRec13[1] = fRec13[0];
			fVec2[1] = fVec2[0];
			fRec17[1] = fRec17[0];
			fRec16[1] = fRec16[0];
			fRec15[2] = fRec15[1];
			fRec15[1] = fRec15[0];
			fVec3[1] = fVec3[0];
			fRec14[1] = fRec14[0];
			fVec4[1] = fVec4[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			IOTA0 = faust_wrap_add(IOTA0, 1);
			fVec6[1] = fVec6[0];
			fRec21[2] = fRec21[1];
			fRec21[1] = fRec21[0];
			fRec20[2] = fRec20[1];
			fRec20[1] = fRec20[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec42[1] = fRec42[0];
			fRec43[1] = fRec43[0];
			fRec44[1] = fRec44[0];
			fRec45[1] = fRec45[0];
			fRec48[1] = fRec48[0];
			fRec49[1] = fRec49[0];
			fRec50[1] = fRec50[0];
			fRec52[1] = fRec52[0];
			fRec53[1] = fRec53[0];
			fRec54[2] = fRec54[1];
			fRec54[1] = fRec54[0];
			fRec55[2] = fRec55[1];
			fRec55[1] = fRec55[0];
			fRec56[2] = fRec56[1];
			fRec56[1] = fRec56[0];
			fRec57[2] = fRec57[1];
			fRec57[1] = fRec57[0];
			fRec58[2] = fRec58[1];
			fRec58[1] = fRec58[0];
			fRec59[2] = fRec59[1];
			fRec59[1] = fRec59[0];
			fRec60[2] = fRec60[1];
			fRec60[1] = fRec60[0];
			fRec61[2] = fRec61[1];
			fRec61[1] = fRec61[0];
			fRec64[1] = fRec64[0];
			fRec63[1] = fRec63[0];
			fRec65[1] = fRec65[0];
		}
	}

};

#endif
