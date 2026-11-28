import Tables
import Std.Tactic
namespace CA2217
abbrev F := Fin 103
abbrev S := Fin 6
abbrev P := F × F
abbrev B := Fin 3

def logval (x : F) : S := ⟨((logs.get! x.val).toNat - 48) % 6, by omega⟩
def chartVal (b : B) (j : Fin 120) (x : F) : S :=
  ⟨((charts.get! ((b.val*120+j.val)*103+x.val)).toNat - 48) % 6, by omega⟩
def proj (b : B) (p : P) : F := if b.val = 0 then p.1 else if b.val = 1 then p.2 else p.1+p.2
def corr (p : P) : F := p.1+p.1+p.2

def distinct3 {α : Type} (p q r : α) : Prop := p ≠ q ∧ p ≠ r ∧ q ≠ r

def shiftP (h : F) (p : P) : P := (p.1+h, p.2-h-h)
def offset (b : B) (h : F) : F := if b.val = 0 then h else if b.val = 1 then (0:F)-h-h else (0:F)-h

inductive Row where
 | const : S → Row
 | seed : B → S → F → Row
 | correction : B → Fin 119 → Row
 deriving DecidableEq

def cell : Row → P → S
 | .const a, _ => a
 | .seed b g sh, p => if proj b p = sh then chartVal b 0 (corr p) else logval (proj b p - sh) + g
 | .correction b j, p => chartVal b ⟨j.val+1, by omega⟩ (corr p)

def rows : List Row := (List.finRange 6).map Row.const ++
 (List.finRange 3).flatMap (fun b => (List.finRange 6).flatMap (fun g => (List.finRange 103).map (Row.seed b g))) ++
 (List.finRange 3).flatMap (fun b => (List.finRange 119).map (Row.correction b))

theorem all_rows (r : Row) : r ∈ rows := by
 cases r with
 | const a => simp [rows, List.mem_map, List.mem_finRange]
 | seed b g sh => simp [rows, List.mem_flatMap, List.mem_map, List.mem_finRange]
 | correction b j => simp [rows, List.mem_flatMap, List.mem_map, List.mem_finRange]

theorem row_count : rows.length = 2217 := by simp [rows, List.length_flatMap]; decide

def covered (p q r : P) (a b c : S) : Prop := ∃ row ∈ rows, cell row p = a ∧ cell row q = b ∧ cell row r = c

theorem cover_mono (p q r : P) (a : S) : covered p q r a a a := ⟨Row.const a, all_rows _, rfl, rfl, rfl⟩
theorem swap12 {p q r : P} {a b c : S} (h : covered p q r a b c) : covered q p r b a c := by
 rcases h with ⟨row, hr, h1,h2,h3⟩; exact ⟨row,hr,h2,h1,h3⟩
theorem swap23 {p q r : P} {a b c : S} (h : covered p q r a b c) : covered p r q a c b := by
 rcases h with ⟨row, hr, h1,h2,h3⟩; exact ⟨row,hr,h1,h3,h2⟩

theorem f_add_sub (a b : F) : a+b-a=b := by apply Fin.ext; simp only [Fin.val_add, Fin.val_sub]; omega
theorem f_sub_add (a b : F) : a-b+b=a := by apply Fin.ext; simp only [Fin.val_add, Fin.val_sub]; omega
theorem f_sub_eq_zero (a b : F) : a-b=0 ↔ a=b := by
 constructor
 · intro h; apply Fin.ext; have hv := congrArg Fin.val h; simp only [Fin.val_sub, Fin.val_zero] at hv; omega
 · intro h; subst b; exact Fin.sub_self
 theorem f_sub_shift (a b c : F) : a-b-(c-b)=a-c := by apply Fin.ext; simp only [Fin.val_sub]; omega
 theorem f_add_sub_shift (a b c : F) : a-(b+c)=(a-b)-c := by apply Fin.ext; simp only [Fin.val_add, Fin.val_sub]; omega
 theorem f_shift_sub (a b c : F) : (a+c)-(b+c)=a-b := by apply Fin.ext; simp only [Fin.val_add, Fin.val_sub]; omega
 theorem f_eq_add_cancel (a b c : F) : a+c=b+c ↔ a=b := by
 constructor
 · intro h; apply Fin.ext; have hv := congrArg Fin.val h; simp only [Fin.val_add] at hv; omega
 · intro h; rw [h]
 theorem s_shift_sub (a b c : S) : (a+c)-(b+c)=a-b := by apply Fin.ext; simp only [Fin.val_add, Fin.val_sub]; omega
 theorem s_sub_add (a b : S) : a-b+b=a := by apply Fin.ext; simp only [Fin.val_add, Fin.val_sub]; omega
 theorem s_add_sub (a b : S) : a+b-a=b := by apply Fin.ext; simp only [Fin.val_add, Fin.val_sub]; omega
 theorem s_eq_add_target (l0 l a b : S) (h : l-l0=b-a) : l+(a-l0)=b := by
 apply Fin.ext; have hv := congrArg Fin.val h; simp only [Fin.val_add, Fin.val_sub] at *; omega
 theorem s_sub_eq_zero (a b : S) : a-b=0 ↔ a=b := by
 constructor
 · intro h; apply Fin.ext; have hv := congrArg Fin.val h; simp only [Fin.val_sub, Fin.val_zero] at hv; omega
 · intro h; subst b; exact Fin.sub_self

def normSeed : Prop := ∀ (u v : F), u ≠ 0 → v ≠ 0 → u ≠ v → ∀ (b c : S), (b ≠ 0 ∨ c ≠ 0) →
  ∃ (s : F), s ≠ 0 ∧ s ≠ u ∧ s ≠ v ∧ logval (u-s)-logval (0-s)=b ∧ logval (v-s)-logval (0-s)=c
end CA2217
