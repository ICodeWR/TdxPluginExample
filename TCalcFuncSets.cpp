#include "stdafx.h"
#include "TCalcFuncSets.h"
#include <cmath>


//生成的dll及相关依赖dll请拷贝到通达信安装目录的T0002/dlls/下面,再在公式管理器进行绑定

#if 0
// 输入: pfINa=HIGH, pfINb=LOW, pfINc=CLOSE
// 输出: (CLOSE - (HIGH+LOW)/2) / ((HIGH-LOW)+1e-6)
void CLOSE_CENTER_BIAS(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc) {
	for (int i = 0; i < DataLen; ++i) {
		float h = pfINa[i];
		float l = pfINb[i];
		float c = pfINc[i];
		float range = h - l;
		if (range < 1e-5f) {
			pfOUT[i] = 0.0f;
		}
		else {
			float center = (h + l) * 0.5f;
			pfOUT[i] = (c - center) / range;
		}
	}
}

// 输入: pfINa=HIGH, pfINb=LOW, pfINc=CLOSE
// 注意：此处忽略标量参数，固定周期 N=10
void TRIPLE_MOMENTUM(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc) {
	const int N = 10;
	for (int i = 0; i < DataLen; ++i) {
		if (i < N) {
			pfOUT[i] = 0.0f;
			continue;
		}
		float today = (pfINa[i] + pfINb[i] + pfINc[i]) / 3.0f;
		float prev = (pfINa[i - N] + pfINb[i - N] + pfINc[i - N]) / 3.0f;
		if (fabs(prev) < 1e-5f) {
			pfOUT[i] = 0.0f;
		}
		else {
			pfOUT[i] = (today - prev) / prev * 100.0f; // 百分比
		}
	}
}


//加载的函数
PluginTCalcFuncInfo g_CalcFuncSets[] = 
{
	{1,(pPluginFUNC)&CLOSE_CENTER_BIAS},
	{2,(pPluginFUNC)&TRIPLE_MOMENTUM},
	{0,NULL},
};

#endif


// 自定义函数1：收盘价重心偏移
// 输入：pfINa=HIGH(最高价), pfINb=LOW(最低价), pfINc=CLOSE(收盘价)
// 输出：(收盘价 - (最高价+最低价)/2) / (最高价-最低价)（避免除零，增加极小值容错）
void CLOSE_CENTER_BIAS(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc) {
	// 遍历所有数据（对应每一根K线）
	for (int i = 0; i < DataLen; ++i) {
		float high = pfINa[i];    // 当日最高价
		float low = pfINb[i];     // 当日最低价
		float close = pfINc[i];   // 当日收盘价
		float priceRange = high - low; // 当日波动区间

		// 避免除零错误，若波动区间极小，输出0
		if (fabs(priceRange) < 1e-6f) {
			pfOUT[i] = 0.0f;
			continue;
		}

		// 计算重心偏移
		float midPrice = (high + low) * 0.5f; // 当日价格中点
		pfOUT[i] = (close - midPrice) / priceRange;
	}
}


// 自定义函数2：三重动量指标（固定周期N=10）
// 输入：pfINa=HIGH, pfINb=LOW, pfINc=CLOSE
// 输出：(当前均价 - 10周期前均价) / 10周期前均价 * 100（百分比形式）
void TRIPLE_MOMENTUM(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc) {
	const int N = 10; // 动量计算周期
	for (int i = 0; i < DataLen; ++i) {
		// 若当前K线不足N根，输出0
		if (i < N) {
			pfOUT[i] = 0.0f;
			continue;
		}

		// 计算当前均价（高+低+收)/3
		float currAvg = (pfINa[i] + pfINb[i] + pfINc[i]) / 3.0f;
		// 计算N周期前均价
		float prevAvg = (pfINa[i - N] + pfINb[i - N] + pfINc[i - N]) / 3.0f;

		// 避免除零错误
		if (fabs(prevAvg) < 1e-6f) {
			pfOUT[i] = 0.0f;
			continue;
		}

		// 计算动量百分比
		pfOUT[i] = (currAvg - prevAvg) / prevAvg * 100.0f;
	}
}

// 自定义函数表：{函数ID, 函数地址}
PluginTCalcFuncInfo g_CalcFuncSets[] =
{
	{1, (pPluginFUNC)&CLOSE_CENTER_BIAS}, // 函数ID=1，对应重心偏移函数
	{2, (pPluginFUNC)&TRIPLE_MOMENTUM},   // 函数ID=2，对应三重动量函数
	{0, NULL}                             // 结束标记（不可省略）
};

//导出给TCalc的注册函数
BOOL RegisterTdxFunc(PluginTCalcFuncInfo** pFun)
{
	if(*pFun==NULL)
	{
		(*pFun)=g_CalcFuncSets;
		return TRUE;
	}
	return FALSE;
}
