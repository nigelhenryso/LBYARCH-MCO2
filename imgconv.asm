; Nigel Henry So S30G
section .data
    scale dd 255.0

section .text
    global imgCvtGrayFloatToInt

imgCvtGrayFloatToInt:


    ; Calculate total number of pixels
    mov eax, ecx
    imul eax, edx

    ; Initialize pixel counter
    xor r10, r10

convert_loop:

    ; Check if all pixels have been processed
    cmp r10, rax
    jge conversion_done

    ; Load input pixel
    movss xmm0, [r8 + r10*4]

    ; Multiply pixel by 255
    mulss xmm0, [rel scale]
    
    ; Convert result to integer
    cvtss2si r11d, xmm0
o
    ; Store converted pixel
    mov [r9 + r10], r11b

    ; Move to next pixel
    inc r10
    jmp convert_loop

conversion_done:
    ret
