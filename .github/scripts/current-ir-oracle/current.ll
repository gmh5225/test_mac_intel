; ModuleID = '<string>'
source_filename = "current-ir.ll"
target triple = "x86_64-pc-windows-msvc"

; Function Attrs: memory(readwrite, inaccessiblemem: none, target_mem: none)
declare void @adjust(ptr captures(none)) #0

define i32 @bounded(ptr captures(none) %p, i32 %x) {
  call void @adjust(ptr %p)
  %v = load i32, ptr %p, align 4
  %c = icmp samesign ult i32 %x, 16
  %sum = add i32 %v, %x
  %r = select i1 %c, i32 %sum, i32 %v
  ret i32 %r
}

attributes #0 = { memory(readwrite, inaccessiblemem: none, target_mem: none) }
