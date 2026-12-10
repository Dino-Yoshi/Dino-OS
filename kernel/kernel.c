volatile unsigned short *vid = (volatile unsigned short *)0xB8000; // video pointer
int cursor = 0; // cursor

void clear_screen(void){
// clear screen
        for (int i = 0; i < 2000; i++){
            vid[i] = 0x0F20;
        }
        cursor = 0; // reset cursor after screen wipe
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
            } else{ 
                vid[cursor] = 0x0F00 | msg[i];
                cursor++;
            }
            if (cursor >= 2000) {
                scroll();
            }
        }
         
}

void kernel_main(void){
// main for the kernel, currently prints a dummy msg
        clear_screen();
        print("Welcome to DinoOS!\n");
        print("System Initialized!");

        // scroll test

        /*
        for (int i = 0; i < 30; i++){
            print("Scrolling Test!\n");
        }

        print("Scrolling Complete.\n");
        */


        
        
        
        

        
        
    }
