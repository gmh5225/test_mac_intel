# Swift throw notification implementation

This job reads the ARM64 SwiftCore image from the iOS Simulator 26.5 (23F77) runtime installed alongside Xcode 26.5. The expected image UUID is `278DFF77-40C0-3E59-8FE1-7C91FC72144A`. Its only starting symbol is the untyped Swift error notification, `_swift_willThrow`.

The artifact records each selected function's complete instruction interval, direct and indirect branches, load commands, symbol table and fixup context. The report includes the SHA-256 hashes of the full file and the ARM64 slice. Collection uses static file reads and disassembly on the host. The upload contains the selected evidence.
