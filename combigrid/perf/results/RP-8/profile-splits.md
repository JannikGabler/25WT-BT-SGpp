### expensive_interplin_dsg_equi_exp_b1_d5_L5_p16_c100us-t16

samples: 16898  

*per dso*  
47.60 %  perf_e2e  
44.11 %  libgomp.so.1.0.0  
6.34 %  libopenblasp-r0.3.32.so  
1.86 %  [unknown]  

*per symbol*  
47.57 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
44.10 %  [unknown]  [libgomp.so.1.0.0]  
6.34 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.86 %  [unknown]  [[unknown]]  

*per symbol / innermost helper (combigrid + base only)*  

### expensive_interplin_sg_equi_exp_b1_d10_L4_p16_c1us-t16

samples: 35635  

*per dso*  
88.54 %  perf_e2e  
3.32 %  libm.so.6  
2.94 %  libsgppcombigrid.so  
2.82 %  libopenblasp-r0.3.32.so  
1.28 %  libgomp.so.1.0.0  
1.09 %  [unknown]  

*per symbol*  
78.93 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
9.29 %  double sgpp::combigrid::perf::expensive<&sgpp::combigrid::perf::expSum, 490ul,   [perf_e2e]  
2.83 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
2.81 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.02 %  __ieee754_exp_fma  [libm.so.6]  
1.28 %  [unknown]  [libgomp.so.1.0.0]  
1.09 %  [unknown]  [[unknown]]  
1.06 %  exp@@GLIBC_2.29  [libm.so.6]  

*per symbol / innermost helper (combigrid + base only)*  
1.28 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::tools::lin_interpolation::moveToCorner  
0.72 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  <=  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combig  
0.58 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  

### expensive_interplin_sg_equi_exp_b1_d5_L5_p16_c100us_ramp-t16

samples: 36850  

*per dso*  
91.74 %  perf_e2e  
4.15 %  libgomp.so.1.0.0  
2.71 %  libopenblasp-r0.3.32.so  
1.33 %  [unknown]  

*per symbol*  
91.71 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
4.15 %  [unknown]  [libgomp.so.1.0.0]  
2.71 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.33 %  [unknown]  [[unknown]]  

*per symbol / innermost helper (combigrid + base only)*  

### expensive_interplin_sg_equi_exp_b1_d8_L4_p32_c1us_cached-t16

samples: 8959  

*per dso*  
38.31 %  libsgppcombigrid.so  
18.36 %  perf_e2e  
17.75 %  libopenblasp-r0.3.32.so  
14.82 %  [unknown]  
7.70 %  libgomp.so.1.0.0  
1.92 %  libc.so.6  

*per symbol*  
18.53 %  sgpp::combigrid::misc::BoostPointValueTable::find  [libsgppcombigrid.so]  
17.99 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
17.75 %  [unknown]  [libopenblasp-r0.3.32.so]  
14.82 %  [unknown]  [[unknown]]  
7.69 %  [unknown]  [libgomp.so.1.0.0]  
7.68 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
4.82 %  sgpp::combigrid::misc::BoostPointValueTable::insert  [libsgppcombigrid.so]  
3.62 %  std::_Function_handler<double   [libsgppcombigrid.so]  
1.80 %  XXH_INLINE_XXH3_64bits.lto_priv.0  [libsgppcombigrid.so]  
1.11 %  sc::boost_point_value_table::RecordEqual, std::allocator<unsigned int> >::unchecked_rehash  [libsgppcombigrid.so]  

*per symbol / innermost helper (combigrid + base only)*  
10.58 %  sgpp::combigrid::misc::BoostPointValueTable::find  <=  sgpp::combigrid::misc::SpinLock::lock  
3.36 %  sgpp::combigrid::misc::BoostPointValueTable::find  <=  sgpp::combigrid::misc::BoostPointValueTable::find  
2.98 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
2.68 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  <=  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combig  
1.56 %  sgpp::combigrid::misc::BoostPointValueTable::find  <=  sgpp::combigrid::misc::boost_point_value_table::RecordEqual::holds  
1.55 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::tools::lin_interpolation::moveToCorner  
1.31 %  sgpp::combigrid::misc::BoostPointValueTable::insert  <=  sgpp::combigrid::misc::SpinLock::lock  
0.96 %  XXH_INLINE_XXH3_64bits.lto_priv.0  <=  XXH_INLINE_XXH3_64bits.lto_priv.0  
0.79 %  sgpp::combigrid::misc::BoostPointValueTable::find  <=  td::allocator<unsigned int> >::find<sgpp::combigrid::misc::boost_point_value_table::Probe>  
0.61 %  sgpp::combigrid::misc::BoostPointValueTable::insert  <=  sgpp::combigrid::misc::BoostPointValueTable::insert  

### expensive_mivec_dsg_cc_exp_b1_d15_S6_n300_c100us-t16

samples: 18936  

*per dso*  
92.57 %  perf_e2e  
5.29 %  libopenblasp-r0.3.32.so  
1.61 %  [unknown]  

*per symbol*  
92.52 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
5.29 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.61 %  [unknown]  [[unknown]]  

*per symbol / innermost helper (combigrid + base only)*  

### expensive_mivec_dsg_cc_exp_b1_d20_S10_n300_c1us-t16

samples: 21718  

*per dso*  
83.38 %  perf_e2e  
4.77 %  libsgppcombigrid.so  
4.76 %  libopenblasp-r0.3.32.so  
3.84 %  libm.so.6  
1.90 %  libgomp.so.1.0.0  
1.32 %  [unknown]  

*per symbol*  
75.42 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
7.73 %  double sgpp::combigrid::perf::expensive<&sgpp::combigrid::perf::expSum, 490ul,   [perf_e2e]  
4.76 %  [unknown]  [libopenblasp-r0.3.32.so]  
4.01 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  [libsgppcombigrid.so]  
2.70 %  __ieee754_exp_fma  [libm.so.6]  
1.90 %  [unknown]  [libgomp.so.1.0.0]  
1.32 %  [unknown]  [[unknown]]  
0.98 %  exp@@GLIBC_2.29  [libm.so.6]  

*per symbol / innermost helper (combigrid + base only)*  
1.11 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::updateCoeffSums  
0.76 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::misc::ScalarValues::addScaled  
0.72 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::compRowWeights  
0.56 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::SourceFunc::evaluate  
0.53 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::t  

### expensive_mivec_sg_cc_exp_b1_d15_S6_n300_c100us-t16

samples: 31637  

*per dso*  
91.99 %  perf_e2e  
3.54 %  libgomp.so.1.0.0  
3.20 %  libopenblasp-r0.3.32.so  
1.20 %  [unknown]  

*per symbol*  
91.94 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
3.54 %  [unknown]  [libgomp.so.1.0.0]  
3.20 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.20 %  [unknown]  [[unknown]]  

*per symbol / innermost helper (combigrid + base only)*  

### expensive_mivec_sg_cc_exp_b1_d20_S10_n300_c1us-t16

samples: 26269  

*per dso*  
83.40 %  perf_e2e  
5.57 %  libm.so.6  
4.79 %  libgomp.so.1.0.0  
3.66 %  libopenblasp-r0.3.32.so  
1.29 %  [unknown]  
1.29 %  libsgppcombigrid.so  

*per symbol*  
75.12 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
7.90 %  double sgpp::combigrid::perf::expensive<&sgpp::combigrid::perf::expSum, 490ul,   [perf_e2e]  
4.79 %  [unknown]  [libgomp.so.1.0.0]  
3.97 %  __ieee754_exp_fma  [libm.so.6]  
3.66 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.29 %  [unknown]  [[unknown]]  
1.23 %  exp@@GLIBC_2.29  [libm.so.6]  
1.19 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  

*per symbol / innermost helper (combigrid + base only)*  
0.52 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
0.51 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  

### expensive_quad_sg_cc_exp_b1_d10_L4_c100us_cached-t16

samples: 21272  

*per dso*  
92.20 %  perf_e2e  
4.56 %  libopenblasp-r0.3.32.so  
1.42 %  [unknown]  
1.33 %  libgomp.so.1.0.0  

*per symbol*  
92.19 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
4.56 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.42 %  [unknown]  [[unknown]]  
1.33 %  [unknown]  [libgomp.so.1.0.0]  

*per symbol / innermost helper (combigrid + base only)*  

### expensive_quad_sg_cc_exp_b1_d15_L5_c1us-t16

samples: 38737  

*per dso*  
87.83 %  perf_e2e  
5.55 %  libm.so.6  
2.62 %  libopenblasp-r0.3.32.so  
2.03 %  libsgppcombigrid.so  
1.11 %  [unknown]  
0.85 %  libgomp.so.1.0.0  

*per symbol*  
80.14 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
7.35 %  double sgpp::combigrid::perf::expensive<&sgpp::combigrid::perf::expSum, 490ul,   [perf_e2e]  
4.26 %  __ieee754_exp_fma  [libm.so.6]  
2.62 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.99 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
1.11 %  [unknown]  [[unknown]]  
1.08 %  exp@@GLIBC_2.29  [libm.so.6]  
0.84 %  [unknown]  [libgomp.so.1.0.0]  

*per symbol / innermost helper (combigrid + base only)*  
0.97 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
0.64 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  

### interp_dsg_cc_b0_d10_L2_p8-t16

samples: 33818  

*per dso*  
67.40 %  libm.so.6  
13.87 %  perf_e2e  
6.73 %  libgomp.so.1.0.0  
6.62 %  libsgppcombigrid.so  
3.11 %  libopenblasp-r0.3.32.so  
2.25 %  [unknown]  

*per symbol*  
67.40 %  __cos_fma  [libm.so.6]  
11.38 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
6.73 %  [unknown]  [libgomp.so.1.0.0]  
6.59 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  [libsgppcombigrid.so]  
3.11 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.25 %  [unknown]  [[unknown]]  
2.01 %  cos@plt  [perf_e2e]  

*per symbol / innermost helper (combigrid + base only)*  
2.07 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::updateCoeffSums  
1.92 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::t  
1.49 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::compRowWeights  
0.74 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::SourceFunc::evaluate  

### interp_dsg_cc_b0_d2_L12_p64-t16

samples: 23332  

*per dso*  
38.03 %  libgomp.so.1.0.0  
28.18 %  libm.so.6  
13.36 %  perf_e2e  
12.84 %  libsgppcombigrid.so  
4.24 %  libopenblasp-r0.3.32.so  
1.47 %  libc.so.6  

*per symbol*  
38.01 %  [unknown]  [libgomp.so.1.0.0]  
28.18 %  __cos_fma  [libm.so.6]  
11.43 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
10.34 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  [libsgppcombigrid.so]  
4.24 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.44 %  [unknown]  [[unknown]]  
1.27 %  cos@plt  [perf_e2e]  
0.96 %  __memset_avx2_unaligned_erms  [libc.so.6]  
0.72 %  sgpp::combigrid::global_interpolation::OptBarycentricFormula::basisValues  [libsgppcombigrid.so]  
0.66 %  std::_Function_handler<double   [perf_e2e]  

*per symbol / innermost helper (combigrid + base only)*  
2.48 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::updateCoeffSums  
2.44 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::SourceFunc::evaluate  
2.32 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::compRowWeights  
2.02 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::t  
0.82 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::misc::ScalarValues::addScaled  

### interp_dsg_cc_b0_d5_L6_p64-t16

samples: 27462  

*per dso*  
56.35 %  libm.so.6  
16.01 %  libsgppcombigrid.so  
15.49 %  perf_e2e  
7.02 %  libgomp.so.1.0.0  
3.65 %  libopenblasp-r0.3.32.so  
1.16 %  [unknown]  

*per symbol*  
56.35 %  __cos_fma  [libm.so.6]  
13.42 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
13.02 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  [libsgppcombigrid.so]  
7.02 %  [unknown]  [libgomp.so.1.0.0]  
3.65 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.66 %  cos@plt  [perf_e2e]  
1.37 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::build  [libsgppcombigrid.so]  
1.16 %  [unknown]  [[unknown]]  

*per symbol / innermost helper (combigrid + base only)*  
5.21 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::updateCoeffSums  
2.90 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::compRowWeights  
2.67 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::t  
1.51 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::SourceFunc::evaluate  
0.79 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::build  <=  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  
0.54 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::misc::ScalarValues::addScaled  

### interp_dsg_cc_b0_d7_L4_p16-t16

samples: 22982  

*per dso*  
64.38 %  libm.so.6  
15.63 %  perf_e2e  
10.58 %  libsgppcombigrid.so  
4.42 %  libopenblasp-r0.3.32.so  
2.80 %  libgomp.so.1.0.0  
2.14 %  [unknown]  

*per symbol*  
64.38 %  __cos_fma  [libm.so.6]  
13.13 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
9.86 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  [libsgppcombigrid.so]  
4.42 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.80 %  [unknown]  [libgomp.so.1.0.0]  
2.14 %  [unknown]  [[unknown]]  
1.95 %  cos@plt  [perf_e2e]  
0.55 %  std::_Function_handler<double   [perf_e2e]  

*per symbol / innermost helper (combigrid + base only)*  
3.67 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::updateCoeffSums  
2.47 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::t  
2.20 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::compRowWeights  
1.05 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::SourceFunc::evaluate  

### interp_dsg_equi_b0_d3_L5_p64-t16

samples: 18693  

*per dso*  
56.34 %  libgomp.so.1.0.0  
19.77 %  libm.so.6  
11.52 %  libsgppcombigrid.so  
5.56 %  libopenblasp-r0.3.32.so  
3.70 %  perf_e2e  
1.73 %  [unknown]  

*per symbol*  
56.30 %  [unknown]  [libgomp.so.1.0.0]  
9.66 %  __cos_fma  [libm.so.6]  
8.29 %  __ieee754_log_fma  [libm.so.6]  
5.56 %  [unknown]  [libopenblasp-r0.3.32.so]  
3.83 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  [libsgppcombigrid.so]  
3.17 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
2.73 %  sgpp::combigrid::tools::barycentricFormulaWeights  [libsgppcombigrid.so]  
2.54 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::build  [libsgppcombigrid.so]  
1.73 %  [unknown]  [[unknown]]  
1.10 %  log@@GLIBC_2.29  [libm.so.6]  

*per symbol / innermost helper (combigrid + base only)*  
1.40 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::updateCoeffSums  
1.23 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::build  <=  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  
0.90 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::compRowWeights  
0.82 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::t  
0.80 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::build  <=  sgpp::combigrid::tools::ProjectedSubTrieBuilder::appendProjectedChildren  
0.56 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::SourceFunc::evaluate  

### interp_sg_cc_b0_d10_L2_p8-t16

samples: 75789  

*per dso*  
72.93 %  libm.so.6  
15.90 %  perf_e2e  
4.79 %  libgomp.so.1.0.0  
3.59 %  libsgppcombigrid.so  
1.42 %  [unknown]  
1.37 %  libopenblasp-r0.3.32.so  

*per symbol*  
72.93 %  __cos_fma  [libm.so.6]  
13.18 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
4.79 %  [unknown]  [libgomp.so.1.0.0]  
3.59 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
2.31 %  cos@plt  [perf_e2e]  
1.42 %  [unknown]  [[unknown]]  
1.37 %  [unknown]  [libopenblasp-r0.3.32.so]  

*per symbol / innermost helper (combigrid + base only)*  
2.05 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
0.69 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  

### interp_sg_cc_b0_d2_L12_p64-t16

samples: 16755  

*per dso*  
46.09 %  libm.so.6  
21.86 %  perf_e2e  
16.03 %  libgomp.so.1.0.0  
7.97 %  libsgppcombigrid.so  
6.17 %  libopenblasp-r0.3.32.so  
1.68 %  [unknown]  

*per symbol*  
46.09 %  __cos_fma  [libm.so.6]  
18.48 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
16.03 %  [unknown]  [libgomp.so.1.0.0]  
7.18 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
6.17 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.43 %  cos@plt  [perf_e2e]  
1.68 %  [unknown]  [[unknown]]  
0.94 %  std::_Function_handler<double   [perf_e2e]  
0.54 %  sgpp::combigrid::global_interpolation::OptBarycentricFormula::basisValues  [libsgppcombigrid.so]  

*per symbol / innermost helper (combigrid + base only)*  
3.93 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
2.16 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
0.66 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::misc::ScalarValues::addScaled  

### interp_sg_cc_b0_d5_L6_p64-t16

samples: 54559  

*per dso*  
70.00 %  libm.so.6  
20.49 %  perf_e2e  
6.06 %  libsgppcombigrid.so  
1.86 %  libopenblasp-r0.3.32.so  
0.93 %  [unknown]  
0.65 %  libgomp.so.1.0.0  

*per symbol*  
70.00 %  __cos_fma  [libm.so.6]  
17.51 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
5.95 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
2.45 %  cos@plt  [perf_e2e]  
1.86 %  [unknown]  [libopenblasp-r0.3.32.so]  
0.93 %  [unknown]  [[unknown]]  
0.65 %  [unknown]  [libgomp.so.1.0.0]  
0.52 %  std::_Function_handler<double   [perf_e2e]  

*per symbol / innermost helper (combigrid + base only)*  
2.84 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
1.92 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
0.51 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::misc::ScalarValues::addScaled  

### interp_sg_cc_b0_d7_L4_p16-t16

samples: 47883  

*per dso*  
71.75 %  libm.so.6  
19.15 %  perf_e2e  
4.90 %  libsgppcombigrid.so  
2.02 %  libopenblasp-r0.3.32.so  
1.32 %  [unknown]  
0.86 %  libgomp.so.1.0.0  

*per symbol*  
71.75 %  __cos_fma  [libm.so.6]  
16.12 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
4.87 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
2.46 %  cos@plt  [perf_e2e]  
2.02 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.32 %  [unknown]  [[unknown]]  
0.86 %  [unknown]  [libgomp.so.1.0.0]  
0.57 %  std::_Function_handler<double   [perf_e2e]  

*per symbol / innermost helper (combigrid + base only)*  
2.70 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
1.21 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  

### interp_sg_cheb1_b0_d3_L6_p64-t16

samples: 9716  

*per dso*  
45.39 %  libm.so.6  
21.05 %  libgomp.so.1.0.0  
10.52 %  libsgppcombigrid.so  
10.24 %  libopenblasp-r0.3.32.so  
9.81 %  perf_e2e  
2.53 %  [unknown]  

*per symbol*  
27.09 %  __cos_fma  [libm.so.6]  
21.04 %  [unknown]  [libgomp.so.1.0.0]  
14.32 %  __ieee754_log_fma  [libm.so.6]  
10.24 %  [unknown]  [libopenblasp-r0.3.32.so]  
8.39 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
6.01 %  sgpp::combigrid::tools::barycentricFormulaWeights  [libsgppcombigrid.so]  
3.13 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
2.68 %  log@@GLIBC_2.29  [libm.so.6]  
2.53 %  [unknown]  [[unknown]]  
1.08 %  cos@plt  [perf_e2e]  

*per symbol / innermost helper (combigrid + base only)*  
1.40 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
1.09 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  

### interp_sg_cheb1_b0_d5_L4_p64-t16

samples: 20787  

*per dso*  
63.75 %  libm.so.6  
18.04 %  perf_e2e  
6.64 %  libsgppcombigrid.so  
5.28 %  libgomp.so.1.0.0  
4.75 %  libopenblasp-r0.3.32.so  
1.25 %  [unknown]  

*per symbol*  
62.68 %  __cos_fma  [libm.so.6]  
15.58 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
5.74 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
5.28 %  [unknown]  [libgomp.so.1.0.0]  
4.75 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.94 %  cos@plt  [perf_e2e]  
1.25 %  [unknown]  [[unknown]]  
0.70 %  __ieee754_log_fma  [libm.so.6]  
0.52 %  std::_Function_handler<double   [perf_e2e]  
0.51 %  sgpp::combigrid::tools::barycentricFormulaWeights  [libsgppcombigrid.so]  

*per symbol / innermost helper (combigrid + base only)*  
2.88 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
1.60 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
0.51 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::misc::ScalarValues::addScaled  

### interp_sg_equi_b0_d3_L5_p64-t16

samples: 9725  

*per dso*  
45.85 %  libm.so.6  
19.20 %  libgomp.so.1.0.0  
10.72 %  perf_e2e  
10.45 %  libopenblasp-r0.3.32.so  
10.14 %  libsgppcombigrid.so  
2.60 %  [unknown]  

*per symbol*  
31.56 %  __cos_fma  [libm.so.6]  
19.17 %  [unknown]  [libgomp.so.1.0.0]  
10.85 %  __ieee754_log_fma  [libm.so.6]  
10.44 %  [unknown]  [libopenblasp-r0.3.32.so]  
9.19 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
4.76 %  sgpp::combigrid::tools::barycentricFormulaWeights  [libsgppcombigrid.so]  
3.80 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
2.60 %  [unknown]  [[unknown]]  
2.10 %  log@@GLIBC_2.29  [libm.so.6]  
1.04 %  cos@plt  [perf_e2e]  

*per symbol / innermost helper (combigrid + base only)*  
1.72 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
1.32 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  

### interplin_dsg_equi_b1_d10_L5_p32-t16

samples: 23495  

*per dso*  
58.10 %  libm.so.6  
12.15 %  libsgppcombigrid.so  
11.82 %  libgomp.so.1.0.0  
11.08 %  perf_e2e  
4.34 %  libopenblasp-r0.3.32.so  
2.06 %  [unknown]  

*per symbol*  
58.10 %  __cos_fma  [libm.so.6]  
11.82 %  [unknown]  [libgomp.so.1.0.0]  
9.12 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
6.07 %  void sgpp::combigrid::tools::dsg_lin_interpolation::  [libsgppcombigrid.so]  
5.75 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  [libsgppcombigrid.so]  
4.34 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.06 %  [unknown]  [[unknown]]  
1.79 %  cos@plt  [perf_e2e]  

*per symbol / innermost helper (combigrid + base only)*  
4.99 %  void sgpp::combigrid::tools::dsg_lin_interpolation::  <=  ombigrid::tools::dsg_lin_interpolation::evaluateBlock<sgpp::combigrid::misc::ScalarValues>  
2.99 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  <=  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  
2.45 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  <=  pushToIds  
0.84 %  void sgpp::combigrid::tools::dsg_lin_interpolation::  <=  sgpp::combigrid::SourceFunc::evaluate  

### interplin_dsg_equi_b1_d2_L16_p16384-t16

samples: 4755  

*per dso*  
33.35 %  libgomp.so.1.0.0  
33.27 %  libopenblasp-r0.3.32.so  
18.80 %  libsgppcombigrid.so  
5.80 %  [unknown]  
5.26 %  libm.so.6  
1.83 %  perf_e2e  

*per symbol*  
33.35 %  [unknown]  [libgomp.so.1.0.0]  
33.27 %  [unknown]  [libopenblasp-r0.3.32.so]  
7.51 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  [libsgppcombigrid.so]  
5.80 %  [unknown]  [[unknown]]  
5.26 %  __cos_fma  [libm.so.6]  
5.13 %  void sgpp::combigrid::tools::dsg_lin_interpolation::  [libsgppcombigrid.so]  
1.70 %  sgpp::combigrid::tools::dsg_lin_interpolation::prepareDimension  [libsgppcombigrid.so]  
1.70 %  sgpp::combigrid::tools::dsg_lin_interpolation::  [libsgppcombigrid.so]  
1.47 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
1.14 %  sgpp::combigrid::tools::dsg_lin_interpolation::lowerBoundFrom  [libsgppcombigrid.so]  

*per symbol / innermost helper (combigrid + base only)*  
3.05 %  void sgpp::combigrid::tools::dsg_lin_interpolation::  <=  ombigrid::tools::dsg_lin_interpolation::evaluateBlock<sgpp::combigrid::misc::ScalarValues>  
2.92 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  <=  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  
2.80 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  <=  pushToIds  
1.32 %  sgpp::combigrid::tools::dsg_lin_interpolation::  <=  sgpp::combigrid::tools::dsg_lin_interpolation::  
1.07 %  void sgpp::combigrid::tools::dsg_lin_interpolation::  <=  sgpp::combigrid::SourceFunc::evaluate  
0.69 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  <=  transformDim0Fiber  
0.57 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  <=  slotOfId  

### interplin_dsg_equi_b1_d5_L8_p1024-t16

samples: 19802  

*per dso*  
29.79 %  libsgppcombigrid.so  
27.43 %  libgomp.so.1.0.0  
26.87 %  libm.so.6  
7.03 %  perf_e2e  
5.16 %  libopenblasp-r0.3.32.so  
3.20 %  [unknown]  

*per symbol*  
27.34 %  [unknown]  [libgomp.so.1.0.0]  
26.87 %  __cos_fma  [libm.so.6]  
21.14 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  [libsgppcombigrid.so]  
6.04 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
5.79 %  void sgpp::combigrid::tools::dsg_lin_interpolation::  [libsgppcombigrid.so]  
5.16 %  [unknown]  [libopenblasp-r0.3.32.so]  
3.20 %  [unknown]  [[unknown]]  
1.96 %  sgpp::combigrid::tools::dsg_lin_interpolation::  [libsgppcombigrid.so]  
0.81 %  cos@plt  [perf_e2e]  
0.57 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformDimension  [libsgppcombigrid.so]  

*per symbol / innermost helper (combigrid + base only)*  
9.98 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  <=  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  
7.38 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  <=  pushToIds  
3.72 %  void sgpp::combigrid::tools::dsg_lin_interpolation::  <=  ombigrid::tools::dsg_lin_interpolation::evaluateBlock<sgpp::combigrid::misc::ScalarValues>  
1.41 %  sgpp::combigrid::tools::dsg_lin_interpolation::  <=  sgpp::combigrid::tools::dsg_lin_interpolation::  
1.23 %  void sgpp::combigrid::tools::dsg_lin_interpolation::  <=  sgpp::combigrid::SourceFunc::evaluate  
1.17 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  <=  sgpp::combigrid::misc::DSGLinInterpIndex::fiberBlocks  
0.88 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  <=  sgpp::combigrid::misc::SGNodeHandler::slotIdx  
0.82 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  <=  slotOfId  
0.66 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  <=  transformDim0Fiber  
0.55 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformDimension  <=  sgpp::combigrid::tools::dsg_lin_interpolation::transformDimension  

### interplin_dsg_equi_b1_d8_L5_p256-t16

samples: 21237  

*per dso*  
47.89 %  libm.so.6  
17.84 %  libgomp.so.1.0.0  
16.47 %  libsgppcombigrid.so  
10.68 %  perf_e2e  
4.64 %  libopenblasp-r0.3.32.so  
1.89 %  [unknown]  

*per symbol*  
47.89 %  __cos_fma  [libm.so.6]  
17.82 %  [unknown]  [libgomp.so.1.0.0]  
9.63 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  [libsgppcombigrid.so]  
8.86 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
6.17 %  void sgpp::combigrid::tools::dsg_lin_interpolation::  [libsgppcombigrid.so]  
4.64 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.89 %  [unknown]  [[unknown]]  
1.60 %  cos@plt  [perf_e2e]  
0.54 %  __memset_avx2_unaligned_erms  [libc.so.6]  

*per symbol / innermost helper (combigrid + base only)*  
4.78 %  void sgpp::combigrid::tools::dsg_lin_interpolation::  <=  ombigrid::tools::dsg_lin_interpolation::evaluateBlock<sgpp::combigrid::misc::ScalarValues>  
4.70 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  <=  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  
3.89 %  sgpp::combigrid::tools::dsg_lin_interpolation::transformFiber  <=  pushToIds  
1.04 %  void sgpp::combigrid::tools::dsg_lin_interpolation::  <=  sgpp::combigrid::SourceFunc::evaluate  

### interplin_sg_equi_b1_d10_L5_p32-t16

samples: 88079  

*per dso*  
75.50 %  libm.so.6  
14.84 %  perf_e2e  
6.50 %  libsgppcombigrid.so  
1.35 %  [unknown]  
1.15 %  libopenblasp-r0.3.32.so  
0.65 %  libgomp.so.1.0.0  

*per symbol*  
75.50 %  __cos_fma  [libm.so.6]  
12.07 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
6.20 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
2.44 %  cos@plt  [perf_e2e]  
1.35 %  [unknown]  [[unknown]]  
1.15 %  [unknown]  [libopenblasp-r0.3.32.so]  
0.65 %  [unknown]  [libgomp.so.1.0.0]  

*per symbol / innermost helper (combigrid + base only)*  
2.41 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  <=  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combig  
2.05 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::tools::lin_interpolation::moveToCorner  
1.33 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  

### interplin_sg_equi_b1_d5_L8_p1024-t16

samples: 31848  

*per dso*  
57.65 %  libm.so.6  
16.21 %  perf_e2e  
13.63 %  libsgppcombigrid.so  
7.90 %  libgomp.so.1.0.0  
3.11 %  libopenblasp-r0.3.32.so  
1.41 %  [unknown]  

*per symbol*  
57.65 %  __cos_fma  [libm.so.6]  
13.35 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
8.47 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
7.88 %  [unknown]  [libgomp.so.1.0.0]  
4.78 %  sgpp::combigrid::tools::lin_interpolation::prepareCorners  [libsgppcombigrid.so]  
3.11 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.02 %  cos@plt  [perf_e2e]  
1.41 %  [unknown]  [[unknown]]  
0.83 %  std::_Function_handler<double   [perf_e2e]  

*per symbol / innermost helper (combigrid + base only)*  
3.24 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  <=  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combig  
2.37 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
2.33 %  sgpp::combigrid::tools::lin_interpolation::prepareCorners  <=  findNeighbors  
2.01 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::tools::lin_interpolation::moveToCorner  
1.26 %  sgpp::combigrid::tools::lin_interpolation::prepareCorners  <=  sgpp::combigrid::tools::lin_interpolation::fillWeightTable  
0.54 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::misc::ScalarValues::addScaled  

### interplin_sg_equi_b1_d8_L5_p256-t16

samples: 59318  

*per dso*  
71.46 %  libm.so.6  
15.78 %  perf_e2e  
7.67 %  libsgppcombigrid.so  
2.16 %  libgomp.so.1.0.0  
1.64 %  libopenblasp-r0.3.32.so  
1.26 %  [unknown]  

*per symbol*  
71.46 %  __cos_fma  [libm.so.6]  
13.04 %  sgpp::combigrid::perf::cosProd  [perf_e2e]  
7.01 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
2.32 %  cos@plt  [perf_e2e]  
2.16 %  [unknown]  [libgomp.so.1.0.0]  
1.64 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.26 %  [unknown]  [[unknown]]  
0.63 %  sgpp::combigrid::tools::lin_interpolation::prepareCorners  [libsgppcombigrid.so]  

*per symbol / innermost helper (combigrid + base only)*  
2.52 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  <=  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combig  
2.23 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::tools::lin_interpolation::moveToCorner  
1.75 %  ::combigrid::tools::lin_interpolation::sumOverCorners<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  

### mivec_sg_cc_exp_b1_d10_S12_n1000-t16

samples: 23514  

*per dso*  
43.19 %  libm.so.6  
31.18 %  perf_e2e  
13.07 %  libsgppcombigrid.so  
6.81 %  libgomp.so.1.0.0  
4.26 %  libopenblasp-r0.3.32.so  
1.43 %  [unknown]  

*per symbol*  
26.93 %  sgpp::combigrid::perf::expSum  [perf_e2e]  
20.94 %  exp@@GLIBC_2.29  [libm.so.6]  
20.75 %  __ieee754_exp_fma  [libm.so.6]  
12.81 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
6.81 %  [unknown]  [libgomp.so.1.0.0]  
4.26 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.54 %  exp@plt  [perf_e2e]  
1.71 %  std::_Function_handler<double   [perf_e2e]  
1.50 %  __exp_finite@GLIBC_2.15@plt  [libm.so.6]  
1.43 %  [unknown]  [[unknown]]  

*per symbol / innermost helper (combigrid + base only)*  
7.46 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
3.70 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
1.20 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::misc::ScalarValues::addScaled  

### mivec_sg_cc_exp_b1_d15_S10_n300-t16

samples: 5667  

*per dso*  
36.30 %  libgomp.so.1.0.0  
21.85 %  libm.so.6  
18.07 %  libopenblasp-r0.3.32.so  
14.06 %  perf_e2e  
5.95 %  libsgppcombigrid.so  
3.64 %  [unknown]  

*per symbol*  
36.28 %  [unknown]  [libgomp.so.1.0.0]  
18.07 %  [unknown]  [libopenblasp-r0.3.32.so]  
14.01 %  __ieee754_exp_fma  [libm.so.6]  
12.48 %  sgpp::combigrid::perf::expSum  [perf_e2e]  
7.39 %  exp@@GLIBC_2.29  [libm.so.6]  
5.19 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
3.64 %  [unknown]  [[unknown]]  
0.95 %  exp@plt  [perf_e2e]  
0.64 %  std::_Function_handler<double   [perf_e2e]  

*per symbol / innermost helper (combigrid + base only)*  
2.91 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
1.82 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  

### mivec_sg_cc_exp_b1_d20_S7_n300-t16

samples: 2560  

*per dso*  
43.71 %  libgomp.so.1.0.0  
40.04 %  libopenblasp-r0.3.32.so  
7.50 %  [unknown]  
3.36 %  libm.so.6  
3.12 %  perf_e2e  
1.88 %  libsgppcombigrid.so  

*per symbol*  
43.71 %  [unknown]  [libgomp.so.1.0.0]  
40.04 %  [unknown]  [libopenblasp-r0.3.32.so]  
7.50 %  [unknown]  [[unknown]]  
2.97 %  sgpp::combigrid::perf::expSum  [perf_e2e]  
2.66 %  __ieee754_exp_fma  [libm.so.6]  
1.17 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
0.62 %  exp@@GLIBC_2.29  [libm.so.6]  

*per symbol / innermost helper (combigrid + base only)*  
0.55 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  

### mivec_sg_cc_exp_b1_d5_S16_n1000-t16

samples: 33480  

*per dso*  
44.31 %  libm.so.6  
34.00 %  perf_e2e  
15.69 %  libsgppcombigrid.so  
2.58 %  libopenblasp-r0.3.32.so  
2.34 %  libgomp.so.1.0.0  
1.06 %  [unknown]  

*per symbol*  
27.19 %  sgpp::combigrid::perf::expSum  [perf_e2e]  
23.43 %  __ieee754_exp_fma  [libm.so.6]  
18.63 %  exp@@GLIBC_2.29  [libm.so.6]  
15.66 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
4.16 %  exp@plt  [perf_e2e]  
2.65 %  std::_Function_handler<double   [perf_e2e]  
2.58 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.34 %  [unknown]  [libgomp.so.1.0.0]  
2.25 %  __exp_finite@GLIBC_2.15@plt  [libm.so.6]  
1.06 %  [unknown]  [[unknown]]  

*per symbol / innermost helper (combigrid + base only)*  
9.96 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
3.71 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
1.74 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::misc::ScalarValues::addScaled  

### quad_dsg_cc_uq_b0_d10_L7-t16

samples: 323865  

*per dso*  
46.14 %  perf_e2e  
33.38 %  libsgppcombigrid.so  
19.27 %  libm.so.6  
0.68 %  [unknown]  

*per symbol*  
44.11 %  sgpp::combigrid::perf::uqIntegrand  [perf_e2e]  
33.17 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  [libsgppcombigrid.so]  
10.66 %  __ieee754_exp_fma  [libm.so.6]  
7.76 %  exp@@GLIBC_2.29  [libm.so.6]  
1.14 %  std::_Function_handler<double   [perf_e2e]  
0.89 %  exp@plt  [perf_e2e]  
0.85 %  __exp_finite@GLIBC_2.15@plt  [libm.so.6]  
0.68 %  [unknown]  [[unknown]]  

*per symbol / innermost helper (combigrid + base only)*  
12.10 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::updateCoeffSums  
8.03 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::compRowWeights  
7.19 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::t  
4.06 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::SourceFunc::evaluate  
1.27 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::misc::ScalarValues::addScaled  
0.53 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::misc::ScalarValues::evaluate  

### quad_dsg_cc_uq_b0_d7_L10-t16

samples: 68409  

*per dso*  
39.89 %  perf_e2e  
35.28 %  libsgppcombigrid.so  
21.68 %  libm.so.6  
1.46 %  libopenblasp-r0.3.32.so  
0.95 %  [unknown]  
0.69 %  libgomp.so.1.0.0  

*per symbol*  
37.14 %  sgpp::combigrid::perf::uqIntegrand  [perf_e2e]  
34.12 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  [libsgppcombigrid.so]  
11.92 %  __ieee754_exp_fma  [libm.so.6]  
8.79 %  exp@@GLIBC_2.29  [libm.so.6]  
1.46 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.45 %  exp@plt  [perf_e2e]  
1.29 %  std::_Function_handler<double   [perf_e2e]  
0.96 %  __exp_finite@GLIBC_2.15@plt  [libm.so.6]  
0.95 %  [unknown]  [[unknown]]  
0.69 %  [unknown]  [libgomp.so.1.0.0]  

*per symbol / innermost helper (combigrid + base only)*  
12.57 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::updateCoeffSums  
8.13 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::compRowWeights  
6.87 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::t  
4.67 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::SourceFunc::evaluate  
1.36 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::misc::ScalarValues::addScaled  
0.52 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::misc::ScalarValues::evaluate  

### quad_dsg_equi_exp_b0_d10_L7-t16

samples: 252577  

*per dso*  
43.96 %  libsgppcombigrid.so  
30.27 %  libm.so.6  
24.44 %  perf_e2e  
0.69 %  [unknown]  

*per symbol*  
43.69 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  [libsgppcombigrid.so]  
21.16 %  sgpp::combigrid::perf::expSum  [perf_e2e]  
16.99 %  __ieee754_exp_fma  [libm.so.6]  
12.17 %  exp@@GLIBC_2.29  [libm.so.6]  
1.79 %  exp@plt  [perf_e2e]  
1.49 %  std::_Function_handler<double   [perf_e2e]  
1.11 %  __exp_finite@GLIBC_2.15@plt  [libm.so.6]  
0.69 %  [unknown]  [[unknown]]  

*per symbol / innermost helper (combigrid + base only)*  
16.06 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::updateCoeffSums  
11.14 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::compRowWeights  
9.13 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::t  
5.17 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::SourceFunc::evaluate  
1.54 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::misc::ScalarValues::addScaled  
0.65 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::misc::ScalarValues::evaluate  

### quad_dsg_equi_exp_b0_d3_L16-t16

samples: 17318  

*per dso*  
30.21 %  libm.so.6  
29.54 %  libsgppcombigrid.so  
15.21 %  perf_e2e  
15.08 %  libgomp.so.1.0.0  
6.24 %  libopenblasp-r0.3.32.so  
3.01 %  [unknown]  

*per symbol*  
29.11 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  [libsgppcombigrid.so]  
15.87 %  __ieee754_exp_fma  [libm.so.6]  
15.08 %  [unknown]  [libgomp.so.1.0.0]  
12.90 %  exp@@GLIBC_2.29  [libm.so.6]  
10.97 %  sgpp::combigrid::perf::expSum  [perf_e2e]  
6.24 %  [unknown]  [libopenblasp-r0.3.32.so]  
3.01 %  [unknown]  [[unknown]]  
2.54 %  exp@plt  [perf_e2e]  
1.70 %  std::_Function_handler<double   [perf_e2e]  
1.44 %  __exp_finite@GLIBC_2.15@plt  [libm.so.6]  

*per symbol / innermost helper (combigrid + base only)*  
7.70 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::updateCoeffSums  
6.86 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::compRowWeights  
5.98 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::SourceFunc::evaluate  
5.92 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::t  
2.04 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::misc::ScalarValues::addScaled  
0.60 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::misc::ScalarValues::evaluate  

### quad_dsg_equi_exp_b0_d7_L10-t16

samples: 53880  

*per dso*  
45.43 %  libsgppcombigrid.so  
31.42 %  libm.so.6  
19.44 %  perf_e2e  
1.96 %  libopenblasp-r0.3.32.so  
0.91 %  libgomp.so.1.0.0  
0.80 %  [unknown]  

*per symbol*  
43.91 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  [libsgppcombigrid.so]  
15.86 %  sgpp::combigrid::perf::expSum  [perf_e2e]  
15.30 %  __ieee754_exp_fma  [libm.so.6]  
14.85 %  exp@@GLIBC_2.29  [libm.so.6]  
2.08 %  exp@plt  [perf_e2e]  
1.96 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.49 %  std::_Function_handler<double   [perf_e2e]  
1.28 %  __exp_finite@GLIBC_2.15@plt  [libm.so.6]  
0.91 %  [unknown]  [libgomp.so.1.0.0]  
0.80 %  [unknown]  [[unknown]]  

*per symbol / innermost helper (combigrid + base only)*  
16.18 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::updateCoeffSums  
10.52 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::compRowWeights  
8.84 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::t  
5.98 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::SourceFunc::evaluate  
1.76 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::misc::ScalarValues::addScaled  
0.63 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::misc::ScalarValues::evaluate  

### quad_dsg_equi_exp_b1_d15_L7-t16

samples: 55227  

*per dso*  
36.09 %  libsgppcombigrid.so  
31.44 %  libm.so.6  
26.83 %  perf_e2e  
2.50 %  libopenblasp-r0.3.32.so  
2.16 %  libgomp.so.1.0.0  
0.92 %  [unknown]  

*per symbol*  
25.90 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  [libsgppcombigrid.so]  
23.95 %  sgpp::combigrid::perf::expSum  [perf_e2e]  
21.36 %  __ieee754_exp_fma  [libm.so.6]  
9.05 %  exp@@GLIBC_2.29  [libm.so.6]  
8.59 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  [libsgppcombigrid.so]  
2.50 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.16 %  [unknown]  [libgomp.so.1.0.0]  
1.69 %  exp@plt  [perf_e2e]  
1.18 %  std::_Function_handler<double   [perf_e2e]  
1.02 %  __exp_finite@GLIBC_2.15@plt  [libm.so.6]  

*per symbol / innermost helper (combigrid + base only)*  
7.25 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  <=  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  
6.85 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::updateCoeffSums  
6.79 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::compRowWeights  
5.71 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::t  
4.77 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::SourceFunc::evaluate  
1.37 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::misc::ScalarValues::addScaled  

### quad_dsg_equi_exp_b1_d20_L6-t16

samples: 51743  

*per dso*  
38.03 %  libsgppcombigrid.so  
30.32 %  perf_e2e  
25.28 %  libm.so.6  
2.76 %  libopenblasp-r0.3.32.so  
2.33 %  libgomp.so.1.0.0  
1.22 %  [unknown]  

*per symbol*  
27.98 %  sgpp::combigrid::perf::expSum  [perf_e2e]  
22.62 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  [libsgppcombigrid.so]  
16.78 %  __ieee754_exp_fma  [libm.so.6]  
13.28 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  [libsgppcombigrid.so]  
7.74 %  exp@@GLIBC_2.29  [libm.so.6]  
2.76 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.33 %  [unknown]  [libgomp.so.1.0.0]  
1.34 %  exp@plt  [perf_e2e]  
1.22 %  [unknown]  [[unknown]]  
1.00 %  std::_Function_handler<double   [perf_e2e]  

*per symbol / innermost helper (combigrid + base only)*  
11.41 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  <=  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  
6.22 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::compRowWeights  
5.90 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::updateCoeffSums  
4.87 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::t  
4.07 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::SourceFunc::evaluate  
1.19 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::misc::ScalarValues::addScaled  

### quad_sg_cc_uq_b0_d10_L4-t16

samples: 64843  

*per dso*  
58.50 %  perf_e2e  
22.74 %  libm.so.6  
15.85 %  libsgppcombigrid.so  
1.58 %  libopenblasp-r0.3.32.so  
0.81 %  [unknown]  
0.53 %  libgomp.so.1.0.0  

*per symbol*  
55.95 %  sgpp::combigrid::perf::uqIntegrand  [perf_e2e]  
15.85 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
12.55 %  __ieee754_exp_fma  [libm.so.6]  
9.09 %  exp@@GLIBC_2.29  [libm.so.6]  
1.58 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.39 %  std::_Function_handler<double   [perf_e2e]  
1.15 %  exp@plt  [perf_e2e]  
1.09 %  __exp_finite@GLIBC_2.15@plt  [libm.so.6]  
0.81 %  [unknown]  [[unknown]]  
0.53 %  [unknown]  [libgomp.so.1.0.0]  

*per symbol / innermost helper (combigrid + base only)*  
7.91 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
4.32 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
1.45 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::misc::ScalarValues::addScaled  
1.25 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::tools::weighted_sum::updateWeightProducts  
0.92 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::misc::ScalarValues::evaluate  

### quad_sg_cc_uq_b0_d2_L20-t16

samples: 16233  

*per dso*  
40.41 %  libm.so.6  
23.10 %  perf_e2e  
14.09 %  libsgppcombigrid.so  
10.41 %  libopenblasp-r0.3.32.so  
7.66 %  libgomp.so.1.0.0  
4.23 %  [unknown]  

*per symbol*  
20.36 %  sgpp::combigrid::perf::uqIntegrand  [perf_e2e]  
20.29 %  __ieee754_exp_fma  [libm.so.6]  
15.89 %  exp@@GLIBC_2.29  [libm.so.6]  
10.41 %  [unknown]  [libopenblasp-r0.3.32.so]  
10.21 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
7.66 %  [unknown]  [libgomp.so.1.0.0]  
4.23 %  [unknown]  [[unknown]]  
1.64 %  __exp_finite@GLIBC_2.15@plt  [libm.so.6]  
1.64 %  std::_Function_handler<double   [perf_e2e]  
1.64 %  Eigen::internal::kiss_cpx_fft<double>::bfly4  [libsgppcombigrid.so]  

*per symbol / innermost helper (combigrid + base only)*  
6.37 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
2.53 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
1.64 %  Eigen::internal::kiss_cpx_fft<double>::bfly4  <=  Eigen::internal::kiss_cpx_fft<double>::bfly4  
0.97 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::misc::ScalarValues::addScaled  
0.89 %  void Eigen::internal::kiss_cpx_fft<double>::work<std::complex<double> >  <=  void Eigen::internal::kiss_cpx_fft<double>::work<std::complex<double> >  

### quad_sg_equi_exp_b0_d10_L4-t16

samples: 45721  

*per dso*  
40.66 %  libm.so.6  
33.48 %  perf_e2e  
21.92 %  libsgppcombigrid.so  
2.20 %  libopenblasp-r0.3.32.so  
1.04 %  [unknown]  
0.70 %  libgomp.so.1.0.0  

*per symbol*  
28.90 %  sgpp::combigrid::perf::expSum  [perf_e2e]  
21.92 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
21.30 %  __ieee754_exp_fma  [libm.so.6]  
17.91 %  exp@@GLIBC_2.29  [libm.so.6]  
2.76 %  exp@plt  [perf_e2e]  
2.20 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.82 %  std::_Function_handler<double   [perf_e2e]  
1.45 %  __exp_finite@GLIBC_2.15@plt  [libm.so.6]  
1.04 %  [unknown]  [[unknown]]  
0.70 %  [unknown]  [libgomp.so.1.0.0]  

*per symbol / innermost helper (combigrid + base only)*  
10.69 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combi  
6.17 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
2.00 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::misc::ScalarValues::addScaled  
1.71 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::tools::weighted_sum::updateWeightProducts  
1.34 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::misc::ScalarValues::evaluate  

### quad_sg_equi_exp_b0_d2_L20-t16

samples: 16547  

*per dso*  
42.04 %  libm.so.6  
23.80 %  perf_e2e  
15.19 %  libsgppcombigrid.so  
8.39 %  libgomp.so.1.0.0  
7.66 %  libopenblasp-r0.3.32.so  
2.74 %  [unknown]  

*per symbol*  
21.31 %  __ieee754_exp_fma  [libm.so.6]  
18.52 %  exp@@GLIBC_2.29  [libm.so.6]  
16.46 %  sgpp::combigrid::perf::expSum  [perf_e2e]  
15.01 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
8.39 %  [unknown]  [libgomp.so.1.0.0]  
7.66 %  [unknown]  [libopenblasp-r0.3.32.so]  
4.85 %  exp@plt  [perf_e2e]  
2.74 %  [unknown]  [[unknown]]  
2.49 %  std::_Function_handler<double   [perf_e2e]  
2.21 %  __exp_finite@GLIBC_2.15@plt  [libm.so.6]  

*per symbol / innermost helper (combigrid + base only)*  
9.03 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
3.91 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
1.65 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::misc::ScalarValues::addScaled  

### quad_sg_equi_exp_b1_d20_L5-t16

samples: 24958  

*per dso*  
39.54 %  perf_e2e  
36.43 %  libm.so.6  
16.26 %  libsgppcombigrid.so  
3.85 %  libopenblasp-r0.3.32.so  
2.47 %  libgomp.so.1.0.0  
1.41 %  [unknown]  

*per symbol*  
36.63 %  sgpp::combigrid::perf::expSum  [perf_e2e]  
25.68 %  __ieee754_exp_fma  [libm.so.6]  
15.52 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
9.61 %  exp@@GLIBC_2.29  [libm.so.6]  
3.85 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.47 %  [unknown]  [libgomp.so.1.0.0]  
1.72 %  exp@plt  [perf_e2e]  
1.41 %  [unknown]  [[unknown]]  
1.19 %  std::_Function_handler<double   [perf_e2e]  
1.13 %  __exp_finite@GLIBC_2.15@plt  [libm.so.6]  

*per symbol / innermost helper (combigrid + base only)*  
6.49 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
5.79 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
1.34 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::misc::ScalarValues::evaluate  
0.98 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::tools::weighted_sum::updateWeightProducts  
0.92 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::misc::ScalarValues::addScaled  

### quad_sg_equi_sin_b0_d7_L7-t16

samples: 117054  

*per dso*  
74.61 %  libm.so.6  
17.62 %  perf_e2e  
5.82 %  libsgppcombigrid.so  
0.85 %  libopenblasp-r0.3.32.so  
0.71 %  [unknown]  

*per symbol*  
74.61 %  __sin_fma  [libm.so.6]  
13.75 %  sgpp::combigrid::perf::sinProd  [perf_e2e]  
5.82 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
3.35 %  sin@plt  [perf_e2e]  
0.85 %  [unknown]  [libopenblasp-r0.3.32.so]  
0.71 %  [unknown]  [[unknown]]  
0.52 %  std::_Function_handler<double   [perf_e2e]  

*per symbol / innermost helper (combigrid + base only)*  
2.59 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
2.01 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
0.50 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::misc::ScalarValues::addScaled  

### refine_dsg_cc_gauss_b1_d100_root_product_s10_n2M_then_quad_osc_cheap-t1

samples: 3210  

*per dso*  
44.98 %  perf_e2e  
44.08 %  libsgppcombigrid.so  
4.98 %  [unknown]  
4.30 %  libm.so.6  
1.53 %  libc.so.6  

*per symbol*  
32.21 %  sgpp::combigrid::perf::genzGauss  [perf_e2e]  
27.45 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  [libsgppcombigrid.so]  
12.46 %  sgpp::combigrid::perf::genzOsc  [perf_e2e]  
4.98 %  [unknown]  [[unknown]]  
2.34 %  __cos_fma  [libm.so.6]  
1.93 %  sgpp::combigrid::tools::dim_adapt_ref::backwardBoxDifference  [libsgppcombigrid.so]  
1.74 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  [libsgppcombigrid.so]  
1.43 %  sgpp::combigrid::SparseGridBase::computeMetaValues  [libsgppcombigrid.so]  
1.31 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::build  [libsgppcombigrid.so]  
1.06 %  sgpp::combigrid::misc::CTCoeffTrie::CTCoeffTrie  [libsgppcombigrid.so]  

*per symbol / innermost helper (combigrid + base only)*  
23.74 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  <=  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  
1.43 %  sgpp::combigrid::SparseGridBase::computeMetaValues  <=  sgpp::combigrid::SparseGridBase::computeMetaValues  
0.84 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  <=  stedVecView<sgpp::combigrid::misc::CTCoeffTrie::Node const, 2ul, unsigned long>::makeChild  
0.75 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::storeBatchValues  <=  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::isRefinable  
0.75 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  <=  sgpp::combigrid::MIView<unsigned int>::operator[]  
0.53 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::updateCoeffSums  
0.53 %  ls::dsg_weighted_sum::forEachGPWithGlobalWeight<sgpp::combigrid::tools::dsg_weighted_sum::  <=  sgpp::combigrid::tools::dsg_weighted_sum::compRowWeights  
0.53 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::build  <=  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  
0.50 %  sgpp::combigrid::misc::CTCoeffTrie::CTCoeffTrie  <=  writeNodes  

### refine_dsg_cc_gauss_b1_d100_root_product_s10_n2M_then_quad_osc_cheap-t16

samples: 34997  

*per dso*  
59.00 %  libgomp.so.1.0.0  
21.76 %  libsgppcombigrid.so  
10.96 %  perf_e2e  
2.90 %  libopenblasp-r0.3.32.so  
2.26 %  [unknown]  
2.26 %  libm.so.6  

*per symbol*  
59.00 %  [unknown]  [libgomp.so.1.0.0]  
14.37 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  [libsgppcombigrid.so]  
7.89 %  sgpp::combigrid::perf::genzGauss  [perf_e2e]  
2.92 %  sgpp::combigrid::perf::genzOsc  [perf_e2e]  
2.90 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.26 %  [unknown]  [[unknown]]  
1.30 %  sgpp::combigrid::tools::dim_adapt_ref::backwardBoxDifference  [libsgppcombigrid.so]  
1.19 %  __cos_fma  [libm.so.6]  
0.71 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::build  [libsgppcombigrid.so]  
0.70 %  __ieee754_exp_fma  [libm.so.6]  

*per symbol / innermost helper (combigrid + base only)*  
12.46 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  <=  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  

### refine_dsg_cc_gauss_b1_d10_root_product_s1_n10k_then_quad_osc_c100us-t1

samples: 2970  

*per dso*  
97.74 %  perf_e2e  
1.78 %  [unknown]  

*per symbol*  
97.68 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
1.78 %  [unknown]  [[unknown]]  

*per symbol / innermost helper (combigrid + base only)*  

### refine_dsg_cc_gauss_b1_d10_root_product_s1_n10k_then_quad_osc_c100us-t16

samples: 12704  

*per dso*  
46.06 %  perf_e2e  
43.91 %  libgomp.so.1.0.0  
8.15 %  libopenblasp-r0.3.32.so  
1.76 %  [unknown]  

*per symbol*  
45.96 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
43.91 %  [unknown]  [libgomp.so.1.0.0]  
8.15 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.76 %  [unknown]  [[unknown]]  

*per symbol / innermost helper (combigrid + base only)*  

### refine_dsg_cc_gauss_b1_d50_root_product_s10_n1M_then_quad_osc_c1us_cached-t1

samples: 2836  

*per dso*  
55.39 %  perf_e2e  
23.52 %  libsgppcombigrid.so  
13.33 %  [unknown]  
6.42 %  libc.so.6  
1.09 %  libm.so.6  

*per symbol*  
46.54 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
13.33 %  [unknown]  [[unknown]]  
6.45 %  double sgpp::combigrid::perf::expensive<&sgpp::combigrid::perf::genzOsc, 490ul,   [perf_e2e]  
6.24 %  XXH3_hashLong_64b_default.constprop.0  [libsgppcombigrid.so]  
4.76 %  __memmove_avx_unaligned_erms  [libc.so.6]  
3.53 %  sgpp::combigrid::misc::BoostPointValueTable::insert  [libsgppcombigrid.so]  
3.35 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  [libsgppcombigrid.so]  
2.29 %  double sgpp::combigrid::perf::expensive<&sgpp::combigrid::perf::genzGauss, 490ul,   [perf_e2e]  
1.83 %  sgpp::combigrid::misc::BoostPointValueTable::find  [libsgppcombigrid.so]  
1.55 %  sc::boost_point_value_table::RecordEqual, std::allocator<unsigned int> >::unchecked_rehash  [libsgppcombigrid.so]  

*per symbol / innermost helper (combigrid + base only)*  
2.96 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  <=  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  
1.48 %  XXH3_hashLong_64b_default.constprop.0  <=  XXH3_hashLong_64b_default.constprop.0  
1.38 %  XXH3_hashLong_64b_default.constprop.0  <=  XXH3_accumulate_avx2  
1.06 %  XXH3_hashLong_64b_default.constprop.0  <=  _mm256_add_epi64  
0.85 %  sgpp::combigrid::misc::BoostPointValueTable::insert  <=  sgpp::combigrid::misc::BoostPointValueTable::insert  

### refine_dsg_cc_gauss_b1_d50_root_product_s10_n1M_then_quad_osc_c1us_cached-t16

samples: 24603  

*per dso*  
32.40 %  libgomp.so.1.0.0  
24.96 %  perf_e2e  
21.94 %  libsgppcombigrid.so  
12.82 %  [unknown]  
4.48 %  libopenblasp-r0.3.32.so  
2.60 %  libc.so.6  

*per symbol*  
32.39 %  [unknown]  [libgomp.so.1.0.0]  
21.23 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
12.82 %  [unknown]  [[unknown]]  
8.23 %  sgpp::combigrid::misc::BoostPointValueTable::find  [libsgppcombigrid.so]  
4.48 %  [unknown]  [libopenblasp-r0.3.32.so]  
3.18 %  sgpp::combigrid::misc::BoostPointValueTable::insert  [libsgppcombigrid.so]  
2.55 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  [libsgppcombigrid.so]  
2.46 %  XXH3_hashLong_64b_default.constprop.0  [libsgppcombigrid.so]  
2.04 %  double sgpp::combigrid::perf::expensive<&sgpp::combigrid::perf::genzOsc, 490ul,   [perf_e2e]  
1.72 %  __memcmp_avx2_movbe  [libc.so.6]  

*per symbol / innermost helper (combigrid + base only)*  
5.82 %  sgpp::combigrid::misc::BoostPointValueTable::find  <=  sgpp::combigrid::misc::SpinLock::lock  
2.19 %  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  <=  sgpp::combigrid::tools::ProjectedSubTrieBuilder::addChildren  
1.16 %  sgpp::combigrid::misc::BoostPointValueTable::find  <=  sgpp::combigrid::misc::BoostPointValueTable::find  
0.79 %  sgpp::combigrid::misc::BoostPointValueTable::insert  <=  sgpp::combigrid::misc::SpinLock::lock  
0.65 %  XXH3_hashLong_64b_default.constprop.0  <=  XXH3_hashLong_64b_default.constprop.0  

### refine_sg_cc_cont_b0_d2_root_product_s10_n16M_cheap-t1

samples: 1223  

*per dso*  
51.51 %  libm.so.6  
21.91 %  perf_e2e  
18.89 %  libsgppcombigrid.so  
7.11 %  [unknown]  

*per symbol*  
35.40 %  __ieee754_exp_fma  [libm.so.6]  
17.33 %  sgpp::combigrid::perf::genzCont  [perf_e2e]  
14.55 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
10.96 %  exp@@GLIBC_2.29  [libm.so.6]  
7.11 %  [unknown]  [[unknown]]  
3.68 %  std::_Function_handler<double   [perf_e2e]  
2.70 %  __cos_fma  [libm.so.6]  
2.45 %  Eigen::internal::kiss_cpx_fft<double>::bfly4  [libsgppcombigrid.so]  
1.64 %  __sincos_fma  [libm.so.6]  
0.90 %  exp@plt  [perf_e2e]  

*per symbol / innermost helper (combigrid + base only)*  
12.26 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
2.45 %  Eigen::internal::kiss_cpx_fft<double>::bfly4  <=  Eigen::internal::kiss_cpx_fft<double>::bfly4  
1.96 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  

### refine_sg_cc_cont_b0_d2_root_product_s10_n16M_cheap-t16

samples: 22000  

*per dso*  
77.43 %  libgomp.so.1.0.0  
10.29 %  libm.so.6  
3.96 %  libopenblasp-r0.3.32.so  
3.55 %  libsgppcombigrid.so  
2.54 %  [unknown]  
2.15 %  perf_e2e  

*per symbol*  
77.43 %  [unknown]  [libgomp.so.1.0.0]  
4.85 %  exp@@GLIBC_2.29  [libm.so.6]  
3.96 %  [unknown]  [libopenblasp-r0.3.32.so]  
3.82 %  __ieee754_exp_fma  [libm.so.6]  
2.70 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
2.54 %  [unknown]  [[unknown]]  
1.51 %  sgpp::combigrid::perf::genzCont  [perf_e2e]  
0.73 %  __exp_finite@GLIBC_2.15@plt  [libm.so.6]  
0.52 %  __cos_fma  [libm.so.6]  

*per symbol / innermost helper (combigrid + base only)*  
1.52 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
0.75 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  

### refine_sg_cc_cont_b1_d5_root_product_s10_n16M_cheap-t1

samples: 2149  

*per dso*  
46.53 %  perf_e2e  
39.32 %  libm.so.6  
10.52 %  libsgppcombigrid.so  
3.21 %  [unknown]  

*per symbol*  
44.39 %  sgpp::combigrid::perf::genzCont  [perf_e2e]  
26.94 %  __ieee754_exp_fma  [libm.so.6]  
10.52 %  exp@@GLIBC_2.29  [libm.so.6]  
9.40 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
3.21 %  [unknown]  [[unknown]]  
1.68 %  __exp_finite@GLIBC_2.15@plt  [libm.so.6]  
1.35 %  std::_Function_handler<double   [perf_e2e]  
0.79 %  exp@plt  [perf_e2e]  

*per symbol / innermost helper (combigrid + base only)*  
3.49 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
3.40 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
1.07 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::tools::weighted_sum::updateWeightProducts  
0.88 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::misc::ScalarValues::addScaled  
0.56 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::misc::ScalarValues::evaluate  

### refine_sg_cc_cont_b1_d5_root_product_s10_n16M_cheap-t16

samples: 26009  

*per dso*  
34.77 %  libgomp.so.1.0.0  
26.12 %  libm.so.6  
25.73 %  perf_e2e  
7.78 %  libsgppcombigrid.so  
4.00 %  libopenblasp-r0.3.32.so  
1.35 %  [unknown]  

*per symbol*  
34.77 %  [unknown]  [libgomp.so.1.0.0]  
24.43 %  sgpp::combigrid::perf::genzCont  [perf_e2e]  
17.09 %  __ieee754_exp_fma  [libm.so.6]  
8.02 %  exp@@GLIBC_2.29  [libm.so.6]  
6.55 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
4.00 %  [unknown]  [libopenblasp-r0.3.32.so]  
1.35 %  [unknown]  [[unknown]]  
0.87 %  __exp_finite@GLIBC_2.15@plt  [libm.so.6]  
0.71 %  std::_Function_handler<double   [perf_e2e]  
0.60 %  exp@plt  [perf_e2e]  

*per symbol / innermost helper (combigrid + base only)*  
2.76 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
2.52 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  

### refine_sg_cc_gauss_b1_d100_root_product_s10_n2M_cheap-t1

samples: 1624  

*per dso*  
61.82 %  perf_e2e  
23.77 %  libsgppcombigrid.so  
8.44 %  [unknown]  
3.33 %  libm.so.6  
2.28 %  libc.so.6  

*per symbol*  
61.39 %  sgpp::combigrid::perf::genzGauss  [perf_e2e]  
8.44 %  [unknown]  [[unknown]]  
3.88 %  sgpp::combigrid::tools::dim_adapt_ref::backwardBoxDifference  [libsgppcombigrid.so]  
2.89 %  sgpp::combigrid::SparseGridBase::computeMetaValues  [libsgppcombigrid.so]  
1.66 %  sgpp::combigrid::MIDownwardsClosure::find  [libsgppcombigrid.so]  
1.60 %  exp@@GLIBC_2.29  [libm.so.6]  
1.54 %  __ieee754_exp_fma  [libm.so.6]  
1.54 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
1.48 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::storeBatchValues  [libsgppcombigrid.so]  
1.48 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::pointCount  [libsgppcombigrid.so]  

*per symbol / innermost helper (combigrid + base only)*  
2.89 %  sgpp::combigrid::SparseGridBase::computeMetaValues  <=  sgpp::combigrid::SparseGridBase::computeMetaValues  
1.42 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::storeBatchValues  <=  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::isRefinable  
0.86 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
0.86 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::isAdmissible  <=  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::isAdmissible  
0.55 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::collectCandidates  <=  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::collectCandidates  
0.55 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
0.55 %  sgpp::combigrid::DimAdaptRefQuadGainIndicator::gatherKnownValues  <=  sgpp::combigrid::misc::dim_adapt_ref::MIRecordMap<double>::find  

### refine_sg_cc_gauss_b1_d100_root_product_s10_n2M_cheap-t16

samples: 31477  

*per dso*  
73.36 %  libgomp.so.1.0.0  
10.97 %  perf_e2e  
7.65 %  libsgppcombigrid.so  
3.30 %  libopenblasp-r0.3.32.so  
2.02 %  [unknown]  
1.52 %  libm.so.6  

*per symbol*  
73.36 %  [unknown]  [libgomp.so.1.0.0]  
10.85 %  sgpp::combigrid::perf::genzGauss  [perf_e2e]  
3.30 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.02 %  [unknown]  [[unknown]]  
1.78 %  sgpp::combigrid::tools::dim_adapt_ref::backwardBoxDifference  [libsgppcombigrid.so]  
0.94 %  __ieee754_exp_fma  [libm.so.6]  
0.94 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
0.74 %  sgpp::combigrid::SparseGridBase::computeMetaValues  [libsgppcombigrid.so]  
0.73 %  __memcmp_avx2_movbe  [libc.so.6]  
0.56 %  exp@@GLIBC_2.29  [libm.so.6]  

*per symbol / innermost helper (combigrid + base only)*  
0.73 %  sgpp::combigrid::SparseGridBase::computeMetaValues  <=  sgpp::combigrid::SparseGridBase::computeMetaValues  

### refine_sg_cc_gauss_b1_d100_root_product_s1_n1M_c1us-t16

samples: 24808  

*per dso*  
51.72 %  perf_e2e  
37.83 %  libgomp.so.1.0.0  
4.29 %  libopenblasp-r0.3.32.so  
2.97 %  libsgppcombigrid.so  
2.08 %  [unknown]  
0.75 %  libm.so.6  

*per symbol*  
38.62 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
37.83 %  [unknown]  [libgomp.so.1.0.0]  
12.98 %  double sgpp::combigrid::perf::expensive<&sgpp::combigrid::perf::genzGauss, 490ul,   [perf_e2e]  
4.29 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.08 %  [unknown]  [[unknown]]  
1.06 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  

*per symbol / innermost helper (combigrid + base only)*  

### refine_sg_cc_gauss_b1_d100_root_product_s1_n2M_cheap-t1

samples: 1813  

*per dso*  
76.34 %  perf_e2e  
11.86 %  libsgppcombigrid.so  
7.17 %  [unknown]  
2.92 %  libm.so.6  
1.43 %  libc.so.6  

*per symbol*  
76.12 %  sgpp::combigrid::perf::genzGauss  [perf_e2e]  
7.17 %  [unknown]  [[unknown]]  
2.48 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
1.54 %  __ieee754_exp_fma  [libm.so.6]  
1.32 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::isAdmissible  [libsgppcombigrid.so]  
1.27 %  exp@@GLIBC_2.29  [libm.so.6]  
1.05 %  __memcmp_avx2_movbe  [libc.so.6]  
0.99 %  sgpp::combigrid::tools::dim_adapt_ref::backwardBoxDifference  [libsgppcombigrid.so]  
0.88 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::collectCandidates  [libsgppcombigrid.so]  
0.72 %  sgpp::combigrid::tools::weighted_sum::setUpIterDims  [libsgppcombigrid.so]  

*per symbol / innermost helper (combigrid + base only)*  
1.38 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
1.05 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::isAdmissible  <=  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::isAdmissible  
0.83 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
0.50 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::collectCandidates  <=  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::collectCandidates  

### refine_sg_cc_gauss_b1_d100_root_product_s1_n2M_cheap-t16

samples: 27356  

*per dso*  
66.47 %  libgomp.so.1.0.0  
18.84 %  perf_e2e  
5.32 %  libsgppcombigrid.so  
3.58 %  libopenblasp-r0.3.32.so  
2.58 %  libm.so.6  
2.50 %  [unknown]  

*per symbol*  
66.46 %  [unknown]  [libgomp.so.1.0.0]  
18.64 %  sgpp::combigrid::perf::genzGauss  [perf_e2e]  
3.58 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.50 %  [unknown]  [[unknown]]  
1.68 %  __ieee754_exp_fma  [libm.so.6]  
1.35 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
0.85 %  exp@@GLIBC_2.29  [libm.so.6]  
0.53 %  sgpp::combigrid::tools::weighted_sum::setUpIterDims  [libsgppcombigrid.so]  
0.50 %  __memcmp_avx2_movbe  [libc.so.6]  

*per symbol / innermost helper (combigrid + base only)*  
0.66 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  

### refine_sg_cc_gauss_b1_d10_L3_product_s1_n1M_c1us_cached-t16

samples: 21782  

*per dso*  
32.63 %  libsgppcombigrid.so  
26.40 %  perf_e2e  
23.99 %  libgomp.so.1.0.0  
9.92 %  [unknown]  
4.40 %  libopenblasp-r0.3.32.so  
1.74 %  libc.so.6  

*per symbol*  
24.77 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
23.99 %  [unknown]  [libgomp.so.1.0.0]  
14.76 %  sgpp::combigrid::misc::BoostPointValueTable::find  [libsgppcombigrid.so]  
9.92 %  [unknown]  [[unknown]]  
5.90 %  sgpp::combigrid::misc::BoostPointValueTable::insert  [libsgppcombigrid.so]  
5.52 %  std::_Function_handler<double   [libsgppcombigrid.so]  
4.40 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.98 %  XXH_INLINE_XXH3_64bits.lto_priv.0  [libsgppcombigrid.so]  
1.75 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
1.31 %  double sgpp::combigrid::perf::expensive<&sgpp::combigrid::perf::genzGauss, 490ul,   [perf_e2e]  

*per symbol / innermost helper (combigrid + base only)*  
9.09 %  sgpp::combigrid::misc::BoostPointValueTable::find  <=  sgpp::combigrid::misc::SpinLock::lock  
2.34 %  sgpp::combigrid::misc::BoostPointValueTable::find  <=  sgpp::combigrid::misc::BoostPointValueTable::find  
1.61 %  XXH_INLINE_XXH3_64bits.lto_priv.0  <=  XXH_INLINE_XXH3_64bits.lto_priv.0  
1.02 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
1.01 %  sgpp::combigrid::misc::BoostPointValueTable::insert  <=  sgpp::combigrid::misc::SpinLock::lock  
0.97 %  sgpp::combigrid::misc::BoostPointValueTable::insert  <=  sgpp::combigrid::misc::BoostPointValueTable::insert  
0.90 %  sgpp::combigrid::misc::BoostPointValueTable::find  <=  sgpp::combigrid::misc::boost_point_value_table::RecordEqual::holds  
0.72 %  XXH_INLINE_XXH3_64bits.lto_priv.0  <=  XXH3_mix16B  
0.59 %  sgpp::combigrid::misc::BoostPointValueTable::insert  <=  sgpp::combigrid::misc::boost_point_value_table::Shard::bytes  
0.57 %  XXH_INLINE_XXH3_64bits.lto_priv.0  <=  XXH3_len_17to128_64b  

### refine_sg_cc_gauss_b1_d10_root_product_s1_n10k_c100us-t1

samples: 2019  

*per dso*  
98.96 %  perf_e2e  
0.79 %  [unknown]  

*per symbol*  
98.86 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
0.79 %  [unknown]  [[unknown]]  

*per symbol / innermost helper (combigrid + base only)*  

### refine_sg_cc_gauss_b1_d10_root_product_s1_n10k_c100us-t16

samples: 10584  

*per dso*  
50.57 %  libgomp.so.1.0.0  
37.19 %  perf_e2e  
9.55 %  libopenblasp-r0.3.32.so  
2.58 %  [unknown]  

*per symbol*  
50.57 %  [unknown]  [libgomp.so.1.0.0]  
37.15 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
9.55 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.58 %  [unknown]  [[unknown]]  

*per symbol / innermost helper (combigrid + base only)*  

### refine_sg_cc_gauss_b1_d20_root_product_s5_n20k_c100us_cached-t16

samples: 8407  

*per dso*  
44.70 %  perf_e2e  
40.57 %  libgomp.so.1.0.0  
11.80 %  libopenblasp-r0.3.32.so  
2.39 %  [unknown]  

*per symbol*  
44.65 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
40.57 %  [unknown]  [libgomp.so.1.0.0]  
11.80 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.39 %  [unknown]  [[unknown]]  

*per symbol / innermost helper (combigrid + base only)*  

### refine_sg_cc_gauss_b1_d50_root_product_s10_n1M_c1us_cached-t1

samples: 1789  

*per dso*  
40.13 %  perf_e2e  
28.90 %  libsgppcombigrid.so  
20.74 %  [unknown]  
9.61 %  libc.so.6  

*per symbol*  
36.56 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
20.74 %  [unknown]  [[unknown]]  
9.06 %  XXH3_hashLong_64b_default.constprop.0  [libsgppcombigrid.so]  
6.99 %  __memmove_avx_unaligned_erms  [libc.so.6]  
6.20 %  sgpp::combigrid::misc::BoostPointValueTable::insert  [libsgppcombigrid.so]  
3.47 %  double sgpp::combigrid::perf::expensive<&sgpp::combigrid::perf::genzGauss, 490ul,   [perf_e2e]  
2.74 %  sgpp::combigrid::misc::BoostPointValueTable::find  [libsgppcombigrid.so]  
2.68 %  std::_Function_handler<double   [libsgppcombigrid.so]  
2.18 %  sc::boost_point_value_table::RecordEqual, std::allocator<unsigned int> >::unchecked_rehash  [libsgppcombigrid.so]  
2.01 %  __memcmp_avx2_movbe  [libc.so.6]  

*per symbol / innermost helper (combigrid + base only)*  
2.52 %  XXH3_hashLong_64b_default.constprop.0  <=  XXH3_hashLong_64b_default.constprop.0  
1.84 %  XXH3_hashLong_64b_default.constprop.0  <=  XXH3_accumulate_avx2  
1.79 %  XXH3_hashLong_64b_default.constprop.0  <=  _mm256_add_epi64  
1.62 %  sgpp::combigrid::misc::BoostPointValueTable::insert  <=  sgpp::combigrid::misc::BoostPointValueTable::insert  
1.01 %  sgpp::combigrid::misc::BoostPointValueTable::find  <=  td::allocator<unsigned int> >::find<sgpp::combigrid::misc::boost_point_value_table::Probe>  
0.84 %  sgpp::combigrid::misc::BoostPointValueTable::insert  <=  ordEqual, std::allocator<unsigned int> >::nosize_unchecked_emplace_at<unsigned int const&>  
0.78 %  XXH3_hashLong_64b_default.constprop.0  <=  _mm256_xor_si256  
0.78 %  sgpp::combigrid::misc::BoostPointValueTable::insert  <=  ed::detail::foa::group15<boost::unordered::detail::foa::plain_integral>::is_not_overflowed  
0.56 %  XXH3_hashLong_64b_default.constprop.0  <=  _mm256_srli_epi64  
0.56 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  

### refine_sg_cc_gauss_b1_d50_root_product_s10_n1M_c1us_cached-t16

samples: 24984  

*per dso*  
36.82 %  libgomp.so.1.0.0  
23.28 %  libsgppcombigrid.so  
16.40 %  [unknown]  
15.54 %  perf_e2e  
4.05 %  libopenblasp-r0.3.32.so  
3.51 %  libc.so.6  

*per symbol*  
36.80 %  [unknown]  [libgomp.so.1.0.0]  
16.40 %  [unknown]  [[unknown]]  
13.49 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
10.36 %  sgpp::combigrid::misc::BoostPointValueTable::find  [libsgppcombigrid.so]  
4.28 %  sgpp::combigrid::misc::BoostPointValueTable::insert  [libsgppcombigrid.so]  
4.05 %  [unknown]  [libopenblasp-r0.3.32.so]  
3.15 %  XXH3_hashLong_64b_default.constprop.0  [libsgppcombigrid.so]  
2.43 %  __memcmp_avx2_movbe  [libc.so.6]  
2.02 %  double sgpp::combigrid::perf::expensive<&sgpp::combigrid::perf::genzGauss, 490ul,   [perf_e2e]  
1.19 %  sc::boost_point_value_table::RecordEqual, std::allocator<unsigned int> >::unchecked_rehash  [libsgppcombigrid.so]  

*per symbol / innermost helper (combigrid + base only)*  
7.33 %  sgpp::combigrid::misc::BoostPointValueTable::find  <=  sgpp::combigrid::misc::SpinLock::lock  
1.43 %  sgpp::combigrid::misc::BoostPointValueTable::find  <=  sgpp::combigrid::misc::BoostPointValueTable::find  
1.11 %  sgpp::combigrid::misc::BoostPointValueTable::insert  <=  sgpp::combigrid::misc::SpinLock::lock  
0.81 %  XXH3_hashLong_64b_default.constprop.0  <=  XXH3_hashLong_64b_default.constprop.0  
0.61 %  sgpp::combigrid::misc::BoostPointValueTable::insert  <=  sgpp::combigrid::misc::BoostPointValueTable::insert  

### refine_sg_cc_gauss_bnone_d100_root_product_s10_n1M_cheap-t1

samples: 1446  

*per dso*  
39.97 %  libsgppcombigrid.so  
37.21 %  perf_e2e  
13.42 %  [unknown]  
7.40 %  libc.so.6  
1.52 %  libm.so.6  

*per symbol*  
36.79 %  sgpp::combigrid::perf::genzGauss  [perf_e2e]  
13.42 %  [unknown]  [[unknown]]  
5.19 %  sgpp::combigrid::tools::dim_adapt_ref::backwardBoxDifference  [libsgppcombigrid.so]  
5.19 %  __memcmp_avx2_movbe  [libc.so.6]  
5.19 %  sgpp::combigrid::SparseGridBase::computeMetaValues  [libsgppcombigrid.so]  
2.84 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::pointCount  [libsgppcombigrid.so]  
2.77 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::storeBatchValues  [libsgppcombigrid.so]  
2.70 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::isAdmissible  [libsgppcombigrid.so]  
2.49 %  sgpp::combigrid::MIDownwardsClosure::find  [libsgppcombigrid.so]  
1.94 %  __memmove_avx_unaligned_erms  [libc.so.6]  

*per symbol / innermost helper (combigrid + base only)*  
5.19 %  sgpp::combigrid::SparseGridBase::computeMetaValues  <=  sgpp::combigrid::SparseGridBase::computeMetaValues  
2.63 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::storeBatchValues  <=  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::isRefinable  
2.63 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::isAdmissible  <=  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::isAdmissible  
1.59 %  sgpp::combigrid::DimAdaptRefQuadGainIndicator::gatherKnownValues  <=  sgpp::combigrid::misc::dim_adapt_ref::MIRecordMap<double>::find  
0.76 %  sgpp::combigrid::tools::weighted_sum::setUpIterDims  <=  sgpp::combigrid::tools::weighted_sum::setUpIterDims  
0.69 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::collectCandidates  <=  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::collectCandidates  
0.55 %  sgpp::combigrid::tools::sparse_grid::largestFirstOrder  <=  radixPass  
0.55 %  sgpp::combigrid::tools::dim_adapt_ref::backwardBoxDifference  <=  sgpp::combigrid::tools::mi::componentHash  
0.55 %  sgpp::combigrid::tools::dim_adapt_ref::backwardBoxDifference  <=  sgpp::combigrid::tools::numerics::CompensatedSum<double>::add  

### refine_sg_cc_gauss_bnone_d100_root_product_s10_n1M_cheap-t16

samples: 30818  

*per dso*  
81.09 %  libgomp.so.1.0.0  
7.81 %  libsgppcombigrid.so  
3.71 %  perf_e2e  
3.29 %  libopenblasp-r0.3.32.so  
2.26 %  [unknown]  
1.32 %  libc.so.6  

*per symbol*  
81.07 %  [unknown]  [libgomp.so.1.0.0]  
3.68 %  sgpp::combigrid::perf::genzGauss  [perf_e2e]  
3.29 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.26 %  [unknown]  [[unknown]]  
1.92 %  sgpp::combigrid::tools::dim_adapt_ref::backwardBoxDifference  [libsgppcombigrid.so]  
0.92 %  __memcmp_avx2_movbe  [libc.so.6]  
0.77 %  sgpp::combigrid::SparseGridBase::computeMetaValues  [libsgppcombigrid.so]  
0.52 %  sgpp::combigrid::MIDownwardsClosure::find  [libsgppcombigrid.so]  
0.52 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::isAdmissible  [libsgppcombigrid.so]  
0.51 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::pointCount  [libsgppcombigrid.so]  

*per symbol / innermost helper (combigrid + base only)*  
0.77 %  sgpp::combigrid::SparseGridBase::computeMetaValues  <=  sgpp::combigrid::SparseGridBase::computeMetaValues  

### refine_sg_cc_gauss_m4_b1_d50_root_product_s10_n1M_c1us_cached-t16

samples: 25752  

*per dso*  
34.51 %  libgomp.so.1.0.0  
20.55 %  libsgppcombigrid.so  
20.38 %  perf_e2e  
15.37 %  [unknown]  
4.10 %  libopenblasp-r0.3.32.so  
3.71 %  libc.so.6  

*per symbol*  
34.50 %  [unknown]  [libgomp.so.1.0.0]  
15.37 %  [unknown]  [[unknown]]  
13.65 %  sgpp::combigrid::perf::burnChain  [perf_e2e]  
9.26 %  sgpp::combigrid::misc::BoostPointValueTable::find  [libsgppcombigrid.so]  
6.70 %  std::_Function_handler<void   [perf_e2e]  
4.10 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.57 %  XXH3_hashLong_64b_default.constprop.0  [libsgppcombigrid.so]  
2.31 %  sgpp::combigrid::misc::BoostPointValueTable::insert  [libsgppcombigrid.so]  
2.24 %  __memcmp_avx2_movbe  [libc.so.6]  
1.37 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::VectorValues>  [libsgppcombigrid.so]  

*per symbol / innermost helper (combigrid + base only)*  
6.54 %  sgpp::combigrid::misc::BoostPointValueTable::find  <=  sgpp::combigrid::misc::SpinLock::lock  
1.16 %  sgpp::combigrid::misc::BoostPointValueTable::find  <=  sgpp::combigrid::misc::BoostPointValueTable::find  
0.93 %  sgpp::combigrid::misc::BoostPointValueTable::insert  <=  sgpp::combigrid::misc::SpinLock::lock  
0.85 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::VectorValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
0.73 %  XXH3_hashLong_64b_default.constprop.0  <=  XXH3_hashLong_64b_default.constprop.0  

### refine_sg_cc_osc_b1_d50_root_gain_s10_n2M_cheap-t1

samples: 1298  

*per dso*  
53.62 %  perf_e2e  
20.26 %  libm.so.6  
18.57 %  libsgppcombigrid.so  
5.78 %  [unknown]  
1.54 %  libc.so.6  

*per symbol*  
53.08 %  sgpp::combigrid::perf::genzOsc  [perf_e2e]  
20.18 %  __cos_fma  [libm.so.6]  
5.78 %  [unknown]  [[unknown]]  
3.08 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
2.23 %  sgpp::combigrid::tools::dim_adapt_ref::backwardBoxDifference  [libsgppcombigrid.so]  
1.23 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::isAdmissible  [libsgppcombigrid.so]  
1.23 %  sgpp::combigrid::SparseGridBase::computeMetaValues  [libsgppcombigrid.so]  
1.16 %  sgpp::combigrid::MIDownwardsClosure::find  [libsgppcombigrid.so]  
0.92 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::pointCount  [libsgppcombigrid.so]  
0.92 %  __memcmp_avx2_movbe  [libc.so.6]  

*per symbol / innermost helper (combigrid + base only)*  
1.69 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
1.23 %  sgpp::combigrid::SparseGridBase::computeMetaValues  <=  sgpp::combigrid::SparseGridBase::computeMetaValues  
1.08 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::isAdmissible  <=  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::isAdmissible  
0.92 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  
0.69 %  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::storeBatchValues  <=  sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine::isRefinable  
0.54 %  sgpp::combigrid::tools::weighted_sum::setUpIterDims  <=  sgpp::combigrid::tools::weighted_sum::setUpIterDims  

### refine_sg_cc_osc_b1_d50_root_gain_s10_n2M_cheap-t16

samples: 23287  

*per dso*  
69.88 %  libgomp.so.1.0.0  
10.14 %  perf_e2e  
7.49 %  libsgppcombigrid.so  
5.21 %  libm.so.6  
4.35 %  libopenblasp-r0.3.32.so  
2.21 %  [unknown]  

*per symbol*  
69.88 %  [unknown]  [libgomp.so.1.0.0]  
9.80 %  sgpp::combigrid::perf::genzOsc  [perf_e2e]  
5.21 %  __cos_fma  [libm.so.6]  
4.35 %  [unknown]  [libopenblasp-r0.3.32.so]  
2.21 %  [unknown]  [[unknown]]  
1.85 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  [libsgppcombigrid.so]  
1.48 %  sgpp::combigrid::tools::dim_adapt_ref::backwardBoxDifference  [libsgppcombigrid.so]  
0.58 %  sgpp::combigrid::MIDownwardsClosure::find  [libsgppcombigrid.so]  

*per symbol / innermost helper (combigrid + base only)*  
0.93 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combig  
0.61 %  Acc sgpp::combigrid::tools::weighted_sum::sumOverRows<sgpp::combigrid::misc::ScalarValues>  <=  sgpp::combigrid::SourceFunc::evaluate  

