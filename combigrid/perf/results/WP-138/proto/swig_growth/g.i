%module g
%{
#include "g.hpp"
%}
%include std_vector.i
namespace cg { typedef unsigned LvlType; typedef unsigned GPCntType; 
class Growth { public: bool operator==(const Growth& o) const; 
  %extend { unsigned __call__(unsigned l) const { return (*$self)(l); } } 
 private: Growth(); }; }
%std_nodefconst_type(cg::Growth);
namespace std { %template(GrowthVector) vector<cg::Growth>; }
%inline %{
cg::Growth makeDoublingGrowth() { return cg::doublingLvl2GPCntFunction; }
cg::Growth makeLinearGrowth() { return cg::linearLvl2GPCntFunction; }
%}
%pythoncode %{
doublingLvl2GPCntFunction = makeDoublingGrowth()
linearLvl2GPCntFunction = makeLinearGrowth()
%}
namespace cg { class Instr { public: Instr(); void setLvl2GPCntFunc(const Growth& g); void setLvl2GPCntFuncs(const std::vector<Growth>& g); const std::vector<Growth>& getLvl2GPCntFuncs() const; const Growth& getLvl2GPCntFuncForDim(size_t d) const; }; }
