
declare i64 @observe_bank(ptr, ptr)
declare void @observe_guest(ptr, i64)
define i64 @before(ptr %state, ptr %context) {
entry:
  %n = load i8, ptr %context, align 1
  %bound = and i8 %n, 15
  %word = getelementptr i8, ptr %state, i64 3
  %tail = getelementptr i8, ptr %state, i64 58
  br label %loop
loop:
  %i = phi i8 [0, %entry], [%next, %continue]
  %more = icmp ult i8 %i, %bound
  br i1 %more, label %body, label %done
body:
  %old = load i64, ptr %state, align 1
  %slice = trunc i64 %old to i16
  %changed = xor i16 %slice, 1903
  store i16 %changed, ptr %word, align 1
  %wide = load i64, ptr %state, align 1
  %narrow = trunc i64 %wide to i32
  store i32 %narrow, ptr %tail, align 1
  call void @observe_guest(ptr %context, i64 %wide)
  %status = call i64 @observe_bank(ptr %state, ptr %context)
  %bad = icmp ne i64 %status, 0
  br i1 %bad, label %failed, label %continue
continue:
  %after = load i64, ptr %state, align 1
  %adjusted = add i64 %after, 1
  store i64 %adjusted, ptr %state, align 1
  %next = add i8 %i, 1
  br label %loop
done:
  %result = load i64, ptr %state, align 1
  ret i64 %result
failed:
  ret i64 %status
}
define i64 @before_patch(ptr %state, ptr %context) {
entry:
  %seed = load i64, ptr %state, align 1
  %input = load i32, ptr %context, align 1
  %out = getelementptr i8, ptr %state, i64 8
  %half = getelementptr i8, ptr %state, i64 10
  %byte = getelementptr i8, ptr %state, i64 14
  %sum = add i64 %seed, 19
  store i64 %sum, ptr %out, align 1
  store i32 %input, ptr %out, align 1
  %upper = lshr i64 %seed, 37
  %h = trunc i64 %upper to i16
  store i16 %h, ptr %half, align 1
  %b = trunc i64 %seed to i8
  store i8 %b, ptr %byte, align 1
  %result = load i64, ptr %out, align 1
  ret i64 %result
}
