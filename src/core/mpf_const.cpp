//
// Created by wsherman on 3/1/24.
//

#include "mpf_const.h"

namespace cirsim {
const mp_bitcnt_t MpfConst::NUMERIC_PRECISION = 1024; // 128; // 1024

void MpfConst::init() {
    neg_one_ = mpf_class("-1.0");
    zero_ = mpf_class("0.0");
    half_ = mpf_class("0.5");
    one_ = mpf_class("1.0");
    two_ = mpf_class("2.0");
}

const mpf_class& MpfConst::neg_one() {
    return neg_one_;
}

const mpf_class& MpfConst::half() {
    return half_;
}

const mpf_class& MpfConst::zero() {
    return zero_;
}

const mpf_class& MpfConst::one() {
    return one_;
}

const mpf_class& MpfConst::two() {
    return two_;
}

mpf_class MpfConst::neg_one_("-1.0");
mpf_class MpfConst::zero_("0.0");
mpf_class MpfConst::half_("0.5");
mpf_class MpfConst::one_("1.0");
mpf_class MpfConst::two_("2.0");

} // namespace cirsim
