#include "../include/io.h"

volatile unsigned short *vid = (volatile unsigned short *)0xB8000; // video pointer
int cursor = 0; // cursor

void move_cursor(void){
    outb(0x3D4, 0x0F);
    outb(0x3d5, cursor & 0xFF);
    outb(0x3D4, 0x0E);
    outb(0x3D5, cursor >> 8);
}

void clear_screen(void){
// clear screen
        for (int i = 0; i < 2000; i++){
            vid[i] = 0x0F20;
        }
        cursor = 0; // reset cursor after screen wipe
        move_cursor();
}
// scroll funcionality
void scroll(void){
    // row shifting
    for (int i = 0; i < 1920; i++){
        vid[i] = vid[i+80];
    }
    // col shift
    for (int i = 1920; i< 2000; i++){
        vid[i] = 0x0F20;
    }
    cursor = 1920;


}

void print(const char *msg){
// print that tmp, while char aint a null term
        for (int i = 0; msg[i] != '\0'; i++){

            if (msg[i] == '\n'){
                // if new line move cursor to next row.
                cursor = ((cursor / 80) + 1) * 80;
            } else if (msg[i] == '\b'){  // delete and newline support
                if (cursor > 0) {
                    cursor--;
                    vid[cursor] = 0x0F20; //reset it to default
                }

            } else{ 
                vid[cursor] = 0x0F00 | msg[i];
                cursor++;
            }
            if (cursor >= 2000) {
                scroll();
            }
        }
    move_cursor();
         
}
// look up table for keyboard mapping...
static const char keyboard_map[128] = {
    [0x02] = '1', [0x03] = '2',
    [0x04] = '3', [0x05] = '4',
    [0x06] = '5', [0x07] = '6',
    [0x08] = '7', [0x09] = '8',
    [0x0A] = '9', [0x0B] = '0',
    [0x0C] = '-', [0x0D] = '=',
    [0x10] = 'q', [0x11] = 'w',
    [0x12] = 'e', [0x13] = 'r',
    [0x14] = 't', [0x15] = 'y',
    [0x16] = 'u', [0x17] = 'i',
    [0x18] = 'o', [0x19] = 'p',
    [0x1A] = '[', [0x1B] = ']',
    [0x1E] = 'a', [0x1F] = 's',
    [0x20] = 'd', [0x21] = 'f',
    [0x22] = 'g', [0x23] = 'h',
    [0x24] = 'j', [0x25] = 'k',
    [0x26] = 'l', [0x27] = ';',
    [0x28] = '\'', [0x29] = '`',
    [0x2B] = '\\',
    [0x2C] = 'z', [0x2D] = 'x',
    [0x2E] = 'c', [0x2F] = 'v',
    [0x30] = 'b', [0x31] = 'n',
    [0x32] = 'm', [0x33] = ',',
    [0x34] = '.', [0x35] = '/',
    [0x39] = ' ', [0x0E] = '\b',
    [0x1C] = '\n'
};

// user input buffer
#define INPUT_MAX 128
char input_buffer[INPUT_MAX];
unsigned int input_length = 0;

// str compare
int equal(const char *a, const char *b){
    while (*a && *a == *b){ // pointer compare
        a++;
        b++;
    }
    return *a == *b;
}
// info of cpu
void cpu_info(void) {
    unsigned int a, b, c, d;
    // assembly for each int
    __asm__ volatile ("cpuid"
        : "=a"(a), "=b"(b), "=c"(c), "=d"(d)
        : "a"(0));
    /* potentially unsafe
    unsigned int *p = (unsigned int *)vendor;
    p[0] = b;
    p[1] = d;
    p[2] = c;
    vendor[12] = '\0';
    */

    unsigned int vendor[4] = {b,d,c,0};
    print("CPU vendor: ");
    print((char*)vendor);
    print("\n");

}
// printing numbers
void print_num(unsigned int n){
    char buf[11];
    int i = 10;
    buf[i] = '\0';

    do{
        buf[--i] = '0' + n % 10;
        n /= 10;
    } while(n);

    print(buf + i);
}

// memory info
void mem_info(unsigned int magic, unsigned int *info){
    if (magic != 0x2BADB002 || !info || !(info[0] & 1)){ // if any of the memory values are invalid
        print("Memory info unavailable\n");
        return;
    }

    // otherwise print the memory statsj
    print("Lower mem: ");
    print_num(info[1]);
    print(" KiB\n");
    print("Upper mem: ");
    print_num(info[2]);
    print(" KiB\n");
}


void kernel_main(unsigned int magic, unsigned int *info){
// main for the kernel, currently prints a dummy msg
        clear_screen();

        // strt up msg
        print("Welcome to DinoOS!\n");
        print("System Initialized!");
        print("\n> "); // chevron 
        
        // scroll test

        /*
        for (int i = 0; i < 30; i++){
            print("Scrolling Test!\n");
        }

        print("Scrolling Complete.\n");
        */


        // inf loop
        while (1) {
            // control status
            unsigned char status = inb(0x64);

            // read keys
            unsigned char scancode = 0; 

            if (status & 0x01){
                // get key
               scancode = inb(0x60); 
                // is key presseed
                if (!(scancode & 0x80)) {
                    // get char 
                   char character = keyboard_map[scancode];
                    // specifically for user input of 128 characters, no more no less. bounded input.
                    if (character == '\b') { // bkspace
                        if (input_length > 0) {
                            input_length--;
                            input_buffer[input_length] = '\0';
                            print("\b");
                        }
                    } else if (character == '\n'){ // enter
                        print("\n"); // is whatever in the input buffer a command we know?j
                            if(equal(input_buffer, "help")) { 
                                print("Commands: help, clear, about, echo, cpu, mem\n");
                            } else if (equal(input_buffer, "clear")){
                                clear_screen(); // call resp fun
                            } else if (equal(input_buffer, "about")){
                                print("DinoOS v0.1\n"); 

                            } else if (equal(input_buffer, "echo")){ // echo command
                                print("\n"); // empty case
                            } else if ( input_buffer[0] == 'e' &&
                                        input_buffer[1] == 'c' &&
                                        input_buffer[2] == 'h' &&
                                        input_buffer[3] == 'o' &&
                                        input_buffer[4] == ' '){
                                print(input_buffer + 5);
                                print("\n"); // non-empty case
                            } else if (equal(input_buffer, "cpu")){
                                cpu_info(); // call resp func
                            } else if (equal(input_buffer, "mem")){
                                mem_info(magic, info); // call resp func
                            } else if (input_length > 0){
                                print("Unknown command.\n");
                            }


                        print("> ");

                        input_length = 0;
                        input_buffer[0] = '\0';
                            
                    } else if (character != 0 && input_length < INPUT_MAX - 1){ // any other valid character
                        input_buffer[input_length++] = character;
                        input_buffer[input_length] = '\0';
                        
                        char text[2] = {character, '\0'};
                        print(text);
                }
            }
        }
        
        
        

        
        
    }
}
