import Geometry
set_option maxRecDepth 100000
set_option maxHeartbeats 0
namespace CA2217

def col (i : Fin 10609) : P := (⟨i.val/103, by omega⟩,⟨i.val%103, by omega⟩)
theorem col_inj {i j : Fin 10609} (h : col i = col j) : i=j := by
  apply Fin.ext
  have h1 := congrArg (fun p : P => p.1.val) h
  have h2 := congrArg (fun p : P => p.2.val) h
  simp only [col] at h1 h2
  omega

def matrix (i : Fin 2217) (j : Fin 10609) : S := cell (rows.get (Fin.cast row_count.symm i)) (col j)

def IsCovering : Prop := ∀ i j k : Fin 10609, distinct3 i j k → ∀ a b c : S,
  ∃ r : Fin 2217, matrix r i=a ∧ matrix r j=b ∧ matrix r k=c

theorem matrix_correct_from_checks (hseed : normSeed) (hcorner : normCorners) : IsCovering := by
  intro i j k hd a b c
  have hdc : distinct3 (col i) (col j) (col k) :=
    ⟨fun h => hd.1 (col_inj h), fun h => hd.2.1 (col_inj h), fun h => hd.2.2 (col_inj h)⟩
  obtain ⟨row,hrow,h1,h2,h3⟩ := allCovered_from_checks hseed hcorner _ _ _ a b c hdc
  obtain ⟨idx,hidx⟩ := List.get_of_mem hrow
  let r : Fin 2217 := Fin.cast row_count idx
  have hcast : Fin.cast row_count.symm r = idx := by apply Fin.ext; simp only [r,Fin.val_cast]
  refine ⟨r, ?_, ?_, ?_⟩
  · simp only [matrix,hcast,hidx]; exact h1
  · simp only [matrix,hcast,hidx]; exact h2
  · simp only [matrix,hcast,hidx]; exact h3

-- Export the actual finite matrix defined by the theorem, in its lexicographic row-major order.
def exportRaw (path : System.FilePath) : IO Unit := do
  let h ← IO.FS.Handle.mk path IO.FS.Mode.write
  for r in rows do
    let mut out := ByteArray.empty
    for j in List.finRange 10609 do
      out := out.push (UInt8.ofNat (cell r (col j)).val)
    h.write out
end CA2217

def main : IO Unit := CA2217.exportRaw "lean-matrix.u8"
