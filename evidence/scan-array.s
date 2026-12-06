scan_array:
.LFB5:
	.cfi_startproc
	test	rsi, rsi
	je	.L1
	sal	rsi, 4
	lea	rax, [rdi+rsi]
	.p2align 5
	.p2align 4
	.p2align 3
.L4:
	cmp	BYTE PTR 12[rdi], 0
	je	.L3
	mov	ecx, DWORD PTR 8[rdi]
	add	QWORD PTR [rdx+rcx*8], 1
.L3:
	add	rdi, 16
	cmp	rdi, rax
	jne	.L4
.L1:
	ret
	.cfi_endproc
.LFE5:
	.size	scan_array, .-scan_array
