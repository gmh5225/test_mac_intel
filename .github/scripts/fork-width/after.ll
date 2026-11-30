target datalayout = "e-m:w-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-pc-windows-msvc19.33.0"

define dso_local i64 @after_patch(ptr noundef %0, ptr nocapture noundef readonly %1) local_unnamed_addr {
  %3 = load i64, ptr %0, align 1
  %4 = load i32, ptr %1, align 1
  %5 = add i64 %3, 19
  %6 = and i64 %5, -71776123356184576
  %7 = shl i64 %3, 48
  %8 = and i64 %7, 71776119061217280
  %9 = or disjoint i64 %6, %8
  %10 = lshr i64 %3, 21
  %11 = trunc i64 %10 to i32
  %12 = and i32 %11, -65536
  %13 = and i32 %4, 65535
  %14 = or disjoint i32 %12, %13
  %15 = zext i32 %14 to i64
  %16 = or disjoint i64 %9, %15
  %17 = ptrtoint ptr %0 to i64
  %18 = add i64 %17, 8
  %19 = inttoptr i64 %18 to ptr
  store i64 %16, ptr %19, align 1
  ret i64 %16
}
