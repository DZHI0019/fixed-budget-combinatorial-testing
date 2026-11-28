import Core
namespace CA2217
set_option maxRecDepth 100000 in
set_option maxHeartbeats 0 in
theorem normSeed_checked : normSeed := by unfold normSeed; native_decide
end CA2217
