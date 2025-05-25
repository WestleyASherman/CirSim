//
// Created by wsherman on 3/1/24.
//

#ifndef CIRSIM_MPF_CONST_H
#define CIRSIM_MPF_CONST_H

#include <gmpxx.h>

namespace cirsim {

class MpfConst {
public:
    static const mp_bitcnt_t NUMERIC_PRECISION;

    static void init();

    static const mpf_class& neg_one();

    static const mpf_class& zero();

    static const mpf_class& half();

    static const mpf_class& one();

    static const mpf_class& two();

private:
    static mpf_class neg_one_;
    static mpf_class zero_;
    static mpf_class half_;
    static mpf_class one_;
    static mpf_class two_;
};

} // namespace cirsim

#endif //CIRSIM_MPF_CONST_H
