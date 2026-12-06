scan_list:
.LFB5:
	.cfi_startproc
	jmp	.L9
	.p2align 5
	.p2align 4,,10
	.p2align 3
.L4:
	cmp	BYTE PTR 12[rdi], 0
	je	.L3
	mov	eax, DWORD PTR 8[rdi]
	add	QWORD PTR [rsi+rax*8], 1
.L3:
	mov	rdi, QWORD PTR 16[rdi]
.L9:
	test	rdi, rdi
	jne	.L4
	ret
	.cfi_endproc
.LFE5:
	.size	scan_list, .-scan_list
