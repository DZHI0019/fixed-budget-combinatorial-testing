import Exceptional
namespace CA2217
set_option maxRecDepth 100000 in
set_option maxHeartbeats 0 in
theorem normCorners_checked : normCorners := by unfold normCorners; native_decide
end CA2217
