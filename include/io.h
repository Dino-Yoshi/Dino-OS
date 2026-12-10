

// func def in header
//
// reads byte to i/o
static inline unsigned char inb(unsigned short port){

    unsigned char value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port)); // prev compil from touching asm op
    return value;
}

static inline void outb(unsigned short port, unsigned char val){
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port)); // writes byte to i/o
}


