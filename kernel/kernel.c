void kernel_main(void){

        // per pixel
        volatile unsigned short *vid = (volatile unsigned short *)0xB8000;

        // clear screen
        for (int i = 0; i < 2000; i++){
            vid[i] = 0x0F20;
        }

        // hello string tmp
        const char *msg = "Welcome to DinoOS!";

        // print that tmp, while char aint a null term
        for (int i = 0; msg[i] != '\0'; i++){
            vid[i] = 0x0F00 | msg[i];
        }

        
    }
