import Core
namespace CA2217

set_option maxRecDepth 100000 in
set_option maxHeartbeats 0 in
private theorem proj_shift_checked : ∀ (k : B) (h x y : F),
    proj k (shiftP h (x,y)) = proj k (x,y) + offset k h := by native_decide

theorem proj_shift (k : B) (h : F) (p : P) :
    proj k (shiftP h p) = proj k p + offset k h := by
  rcases p with ⟨x,y⟩; exact proj_shift_checked k h x y

set_option maxRecDepth 100000 in
set_option maxHeartbeats 0 in
private theorem corr_shift_checked : ∀ (h x y : F), corr (shiftP h (x,y)) = corr (x,y) := by native_decide

theorem corr_shift (h : F) (p : P) : corr (shiftP h p) = corr p := by
  rcases p with ⟨x,y⟩; exact corr_shift_checked h x y

def shiftRow (h : F) : Row → Row
  | .const a => .const a
  | .seed b g sh => .seed b g (sh+offset b h)
  | .correction b j => .correction b j

theorem cell_shift (h : F) (r : Row) (p : P) : cell (shiftRow h r) (shiftP h p) = cell r p := by
  cases r with
  | const a => rfl
  | seed b g sh => simp only [shiftRow,cell,proj_shift,corr_shift,f_eq_add_cancel,f_shift_sub]
  | correction b j => simp [shiftRow,cell,corr_shift]

def code (a b c : S) : Nat := a.val*36+b.val*6+c.val

theorem code_lt (a b c : S) : code a b c < 216 := by unfold code; omega

theorem code_inj {a b c x y z : S} (h : code a b c = code x y z) : a=x ∧ b=y ∧ c=z := by
  unfold code at h
  constructor
  · apply Fin.ext; omega
  · constructor <;> apply Fin.ext <;> omega

def coverMask (p q r : P) : List Row → Nat
  | [] => 0
  | row::rs => (2 ^ code (cell row p) (cell row q) (cell row r)) ||| coverMask p q r rs

theorem mask_sound (p q r : P) (t : Nat) (rs : List Row) :
    (coverMask p q r rs).testBit t = true ↔
    ∃ row ∈ rs, code (cell row p) (cell row q) (cell row r) = t := by
  induction rs with
  | nil => simp [coverMask]
  | cons row rs ih => simp [coverMask,Nat.testBit_or,Nat.testBit_two_pow,ih]

def normCorners : Prop := ∀ x d : F, d ≠ 0 → coverMask (0,x) (0,x+d) (d,x) rows = 2^216-1

set_option maxRecDepth 100000 in
set_option maxHeartbeats 0 in
theorem full_bit : ∀ t : Fin 216, (2^216-1 : Nat).testBit t.val = true := by decide

theorem cover_corner_norm (hcorner : normCorners) (x d : F) (hd : d≠0) (a b c : S) : covered (0,x) (0,x+d) (d,x) a b c := by
  have hmask : (coverMask (0,x) (0,x+d) (d,x) rows).testBit (code a b c) = true := by
    rw [hcorner x d hd]; exact full_bit ⟨code a b c, code_lt a b c⟩
  obtain ⟨row,hr,hcode⟩ := (mask_sound _ _ _ _ _).mp hmask
  obtain ⟨h1,h2,h3⟩ := code_inj hcode
  exact ⟨row,hr,h1,h2,h3⟩

set_option maxRecDepth 100000 in
set_option maxHeartbeats 0 in
theorem corner_translation : ∀ a b d : F,
  shiftP a (0,a+a+b) = (a,b) ∧
  shiftP a (0,(a+a+b)+d) = (a,b+d) ∧
  shiftP a (d,a+a+b) = (a+d,b) := by native_decide

theorem cover_corner (hcorner : normCorners) (a b d : F) (hd : d≠0) (x y z : S) :
    covered (a,b) (a,b+d) (a+d,b) x y z := by
  obtain ⟨row,hr,h1,h2,h3⟩ := cover_corner_norm hcorner (a+a+b) d hd x y z
  obtain ⟨e1,e2,e3⟩ := corner_translation a b d
  refine ⟨shiftRow a row, all_rows _, ?_, ?_, ?_⟩
  · rw [← e1,cell_shift,h1]
  · rw [← e2,cell_shift,h2]
  · rw [← e3,cell_shift,h3]
end CA2217
