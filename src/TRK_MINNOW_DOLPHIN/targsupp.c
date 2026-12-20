/* MetroTRK targsupp: file-I/O system-call stubs (trap and return).
 * fn_8022A4E8/fn_8022A4F0/fn_8022A4F8 are TRKOpenFile, TRKCloseFile and
 * TRKPositionFile; they keep their symbols.txt names because game code
 * calls them by these names. (targsupp.s is the asm version of this unit.) */

asm void TRKAccessFile(void) {
    nofralloc
    twi 31, r0, 0x0
    blr
}

asm void fn_8022A4E8(void) {
    nofralloc
    twi 31, r0, 0x0
    blr
}

asm void fn_8022A4F0(void) {
    nofralloc
    twi 31, r0, 0x0
    blr
}

asm void fn_8022A4F8(void) {
    nofralloc
    twi 31, r0, 0x0
    blr
}
