volatile unsigned short *vid = (volatile unsigned short *)0xB8000;

void clear_screen(void){
// clear screen
        for (int i = 0; i < 2000; i++){
            vid[i] = 0x0F20;
        }

}

void print(const char *msg){
// print that tmp, while char aint a null term
        for (int i = 0; msg[i] != '\0'; i++){
            vid[i] = 0x0F00 | msg[i];
        }

}

void kernel_main(void){

        clear_screen()
        print("Welcome to DinoOS!")
        
        
        
        

        
        
    }
