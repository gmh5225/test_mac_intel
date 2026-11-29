define double @ordered_choice(float %a, float %b, double %yes, double %no) {
  %c = fcmp olt float %a, %b
  %x = select i1 %c, double %yes, double %no
  ret double %x
}
define double @unordered_choice(float %a, float %b, double %yes, double %no) {
  %c = fcmp uge float %a, %b
  %x = select i1 %c, double %yes, double %no
  ret double %x
}
define i32 @equal_memory(ptr %pa, ptr %pb, i32 %yes, i32 %no) {
  %a = load volatile double, ptr %pa, align 8
  %b = load volatile double, ptr %pb, align 8
  %c = fcmp oeq double %a, %b
  %x = select i1 %c, i32 %yes, i32 %no
  ret i32 %x
}
