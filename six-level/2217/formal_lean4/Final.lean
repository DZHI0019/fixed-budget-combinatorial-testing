import Indexed
import SeedCheck
import CornerCheck
namespace CA2217

/-- The exact 2,217 by 10,609 matrix exported by Indexed.lean.
    Every three distinct columns realize all triples of six symbols. -/
theorem CA_2217_3_10609_6 : IsCovering :=
  matrix_correct_from_checks normSeed_checked normCorners_checked

#print axioms CA_2217_3_10609_6
#print axioms matrix_correct_from_checks
#print axioms normSeed_checked
#print axioms normCorners_checked
#print axioms row_count
end CA2217
