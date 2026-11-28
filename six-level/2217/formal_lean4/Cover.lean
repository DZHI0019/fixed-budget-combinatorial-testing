import Core
namespace CA2217

theorem cover_regular (p q r : P) (a b c : S) (k : B) (hseed : normSeed)
    (hd : distinct3 (proj k p) (proj k q) (proj k r)) : covered p q r a b c := by
  by_cases hmono : b=a ∧ c=a
  · rcases hmono with ⟨hb,hc⟩
    subst b; subst c
    exact cover_mono p q r a
  · have hnm : b-a ≠ 0 ∨ c-a ≠ 0 := by
      by_cases hb : b-a=0
      · exact Or.inr (fun hc => hmono ⟨(s_sub_eq_zero _ _).mp hb, (s_sub_eq_zero _ _).mp hc⟩)
      · exact Or.inl hb
    have hu : proj k q - proj k p ≠ 0 := fun h => hd.1 ((f_sub_eq_zero _ _).mp h).symm
    have hv : proj k r - proj k p ≠ 0 := fun h => hd.2.1 ((f_sub_eq_zero _ _).mp h).symm
    have huv : proj k q - proj k p ≠ proj k r - proj k p := by
      intro h
      have e := congrArg (fun x : F => x + proj k p) h
      simp only [f_sub_add] at e
      exact hd.2.2 e
    rcases hseed _ _ hu hv huv _ _ hnm with ⟨s, hs, hsu, hsv, hb,hc⟩
    let sh := s + proj k p
    let g := a - logval (0-s)
    have ep : proj k p - sh = 0-s := by
      dsimp [sh]; apply Fin.ext; simp only [Fin.val_add,Fin.val_sub,Fin.val_zero]; omega
    have eq : proj k q - sh = proj k q - proj k p - s := by
      dsimp [sh]; apply Fin.ext; simp only [Fin.val_add,Fin.val_sub]; omega
    have er : proj k r - sh = proj k r - proj k p - s := by
      dsimp [sh]; apply Fin.ext; simp only [Fin.val_add,Fin.val_sub]; omega
    have ee : sh-proj k p=s := by
      dsimp [sh]; apply Fin.ext; simp only [Fin.val_add,Fin.val_sub]; omega
    have hp : proj k p ≠ sh := by
      intro h
      have e := congrArg (fun x : F => x-proj k p) h
      change proj k p-proj k p = sh-proj k p at e
      rw [Fin.sub_self,ee] at e
      exact hs e.symm
    have hq : proj k q ≠ sh := by
      intro h
      have e := congrArg (fun x : F => x-proj k p) h
      change proj k q-proj k p = sh-proj k p at e
      rw [ee] at e
      exact hsu e.symm
    have hr : proj k r ≠ sh := by
      intro h
      have e := congrArg (fun x : F => x-proj k p) h
      change proj k r-proj k p = sh-proj k p at e
      rw [ee] at e
      exact hsv e.symm
    refine ⟨Row.seed k g sh, all_rows _, ?_, ?_, ?_⟩
    · simp only [cell, if_neg hp,ep,g]
      exact s_eq_add_target _ _ _ _ (by simp [Fin.sub_self])
    · simp only [cell, if_neg hq,eq,g]; exact s_eq_add_target _ _ _ _ hb
    · simp only [cell, if_neg hr,er,g]; exact s_eq_add_target _ _ _ _ hc
end CA2217
