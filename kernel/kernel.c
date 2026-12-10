volatile unsigned short *vid = (volatile unsigned short *)0xB8000; // video pointer
int cursor = 0; // cursor

void clear_screen(void){
// clear screen
        for (int i = 0; i < 2000; i++){
            vid[i] = 0x0F20;
        }
        cursor = 0; // reset cursor after screen wipe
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
        }
         
}

void kernel_main(void){
// main for the kernel, currently prints a dummy msg
        clear_screen();
        print("Welcome to DinoOS!\n");
        print("System Initialized!");
        
        
        
        

        
        
    }
