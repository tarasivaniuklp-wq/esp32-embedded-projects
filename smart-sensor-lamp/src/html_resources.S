.section .rodata
.balign 4

.global _binary_index_html_start
_binary_index_html_start:
    .incbin "src/index.html"
.global _binary_index_html_end
_binary_index_html_end: