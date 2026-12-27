#ifndef TESTDOANG_H
#define TESTDOANG_H

#include <windows.h>

#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_ENTER 13

int bacaTombol(){
    HANDLE input=GetStdHandle(STD_INPUT_HANDLE);
    INPUT_RECORD record;
    DWORD jumlah;

    while(1){
        ReadConsoleInput(input,&record,1,&jumlah);

        if(record.EventType==KEY_EVENT && record.Event.KeyEvent.bKeyDown){
            WORD tombol=record.Event.KeyEvent.wVirtualKeyCode;

            if(tombol==VK_UP) return KEY_UP;
            if(tombol==VK_DOWN) return KEY_DOWN;
            if(tombol==VK_RETURN) return KEY_ENTER;

            if(tombol=='T' || tombol=='U' || tombol=='H' || tombol=='L' || tombol=='K'){
                return tombol;
            }
        }
    }
}

#endif