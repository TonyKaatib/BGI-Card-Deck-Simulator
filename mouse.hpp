#pragma once

#ifndef MOUSE_HPP
#define MOUSE_HPP

#include <windows.h>

struct Mouse {
	int x;
	int y;
	bool l_button;
	bool r_button;
};

bool KEYDOWN(int vk){
	return (GetAsyncKeyState(vk) &0x8000) != 0;
}

bool keyPressedOnce(int vk, bool& latch) {
    if (KEYDOWN(vk)) {
        if (latch) {
            latch = false;
            return true;
        }
    } else {
        latch = true;
    }
    return false;
}


Mouse initmouse(){
	POINT cursor;
	GetCursorPos(&cursor);
	ScreenToClient(GetActiveWindow(), &cursor);
	
	Mouse mouse;
	mouse.x = cursor.x;
	mouse.y = cursor.y;
	mouse.l_button = KEYDOWN(VK_LBUTTON);
	mouse.r_button = KEYDOWN(VK_RBUTTON);
	return mouse;
}

#endif // !MOUSE_HPP