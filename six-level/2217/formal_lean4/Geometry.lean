import Core
import Cover
import Exceptional
namespace CA2217

theorem some_collision {α : Type} [DecidableEq α] {p q r : α}
    (h : ¬ distinct3 p q r) : p=q ∨ p=r ∨ q=r := by
  by_cases h1 : p=q
  · exact Or.inl h1
  · by_cases h2 : p=r
    · exact Or.inr (Or.inl h2)
    · by_cases h3 : q=r
      · exact Or.inr (Or.inr h3)
      · exact False.elim (h ⟨h1,h2,h3⟩)

theorem p_sum_eq_x {p q : P} (hx : p.1=q.1) (h : p.1+p.2=q.1+q.2) : p=q := by
  apply Prod.ext hx
  apply Fin.ext
  have hv := congrArg Fin.val h
  have hxv := congrArg Fin.val hx
  simp only [Fin.val_add] at hv
  omega

theorem p_sum_eq_y {p q : P} (hy : p.2=q.2) (h : p.1+p.2=q.1+q.2) : p=q := by
  apply Prod.ext _ hy
  apply Fin.ext
  have hv := congrArg Fin.val h
  have hyv := congrArg Fin.val hy
  simp only [Fin.val_add] at hv
  omega

theorem collide_corner (hc : normCorners) (p q r : P) (a b c : S)
    (hd : distinct3 p q r) (hx : p.1=q.1) (hy : p.2=r.2)
    (hcSum : p.1+p.2=q.1+q.2 ∨ p.1+p.2=r.1+r.2 ∨ q.1+q.2=r.1+r.2) :
    covered p q r a b c := by
  have hs : q.1+q.2=r.1+r.2 := by
    rcases hcSum with h | h | h
    · exact False.elim (hd.1 (p_sum_eq_x hx h))
    · exact False.elim (hd.2.1 (p_sum_eq_y hy h))
    · exact h
  let d := q.2-p.2
  have hd0 : d≠0 := by
    intro h; have he := (f_sub_eq_zero _ _).mp h
    exact hd.1 (Prod.ext hx he.symm)
  have eq : q = (p.1,p.2+d) := by
    apply Prod.ext
    · exact hx.symm
    · apply Fin.ext
      dsimp [d]; simp only [Fin.val_add,Fin.val_sub]; omega
  have er : r = (p.1+d,p.2) := by
    apply Prod.ext
    · apply Fin.ext
      have hv := congrArg Fin.val hs
      have hxv := congrArg Fin.val hx
      have hyv := congrArg Fin.val hy
      simp only [Fin.val_add] at hv
      dsimp [d]; simp only [Fin.val_add,Fin.val_sub]; omega
    · exact hy.symm
  have ep : (p.1,p.2) = p := rfl
  rw [eq,er,← ep]
  exact cover_corner hc p.1 p.2 d hd0 a b c

theorem allCovered_from_checks (hseed : normSeed) (hc : normCorners) (p q r : P) (a b c : S) (hd : distinct3 p q r) : covered p q r a b c := by
  by_cases h0 : distinct3 p.1 q.1 r.1
  · exact cover_regular p q r a b c 0 hseed (by simpa [proj] using h0)
  by_cases h1 : distinct3 p.2 q.2 r.2
  · exact cover_regular p q r a b c 1 hseed (by simpa [proj] using h1)
  by_cases h2 : distinct3 (p.1+p.2) (q.1+q.2) (r.1+r.2)
  · exact cover_regular p q r a b c 2 hseed (by simpa [proj] using h2)
  have sx := some_collision h0
  have sy := some_collision h1
  have ss := some_collision h2
  rcases sx with hx | hx | hx <;> rcases sy with hy | hy | hy
  · exact False.elim (hd.1 (Prod.ext hx hy))
  · exact collide_corner hc p q r a b c hd hx hy ss
  · apply swap12
    exact collide_corner hc q p r b a c ⟨Ne.symm hd.1, hd.2.2, hd.2.1⟩ hx.symm hy (by rcases ss with h|h|h; exact Or.inl h.symm; exact Or.inr (Or.inr h); exact Or.inr (Or.inl h))
  · apply swap23
    exact collide_corner hc p r q a c b ⟨hd.2.1,hd.1,Ne.symm hd.2.2⟩ hx hy (by rcases ss with h|h|h; exact Or.inr (Or.inl h); exact Or.inl h; exact Or.inr (Or.inr h.symm))
  · exact False.elim (hd.2.1 (Prod.ext hx hy))
  · apply swap23; apply swap12
    -- r,p,q orientation gives p,r,q then p,q,r.
    exact collide_corner hc r p q c a b ⟨Ne.symm hd.2.1,Ne.symm hd.2.2,hd.1⟩ hx.symm hy.symm (by rcases ss with h|h|h; exact Or.inr (Or.inr h); exact Or.inl h.symm; exact Or.inr (Or.inl h.symm))
  · apply swap12; apply swap23
    -- q,r,p orientation gives q,p,r then p,q,r.
    exact collide_corner hc q r p b c a ⟨hd.2.2,Ne.symm hd.1,Ne.symm hd.2.1⟩ hx hy.symm (by rcases ss with h|h|h; exact Or.inr (Or.inl h.symm); exact Or.inr (Or.inr h.symm); exact Or.inl h)
  · apply swap12; apply swap23; apply swap12
    exact collide_corner hc r q p c b a ⟨Ne.symm hd.2.2,Ne.symm hd.2.1,Ne.symm hd.1⟩ hx.symm hy.symm (by rcases ss with h|h|h; exact Or.inr (Or.inr h.symm); exact Or.inr (Or.inl h.symm); exact Or.inl h.symm)
  · exact False.elim (hd.2.2 (Prod.ext hx hy))
end CA2217
