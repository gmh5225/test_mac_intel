# A freestanding Windows test image needs a registered handler and load config.
.text
.p2align 4
.globl __except_handler3
.safeseh __except_handler3
.section .rdata,"dr"
.p2align 2
.globl __load_config_used
__load_config_used:
  .long 72
  .zero 60
  .long ___safe_se_handler_table
  .long ___safe_se_handler_count
.def @feat.00; .scl 3; .type 0; .endef
.set @feat.00,1
