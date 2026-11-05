#pragma once
#include "Common.h"

namespace BlitzEngine::Input
{
    enum class KeyCode : unsigned
    {
        ESCAPE = VK_ESCAPE, SPACE = VK_SPACE, ENTER = VK_RETURN, TAB = VK_TAB,
        BACKSPACE = VK_BACK, SHIFT = VK_SHIFT, CONTROL = VK_CONTROL, ALT = VK_MENU,
        LEFT = VK_LEFT, RIGHT = VK_RIGHT, UP = VK_UP, DOWN = VK_DOWN,
        HOME = VK_HOME, END = VK_END, INSERT = VK_INSERT, DELETEKEY = VK_DELETE,
        PAGEUP = VK_PRIOR, PAGEDOWN = VK_NEXT,
        F1 = VK_F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,
        A = 'A', B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
        ZERO = '0', ONE, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE,
        LBRACKET = VK_OEM_4, RBRACKET = VK_OEM_6, BACKSLASH = VK_OEM_5,
        SEMICOLON = VK_OEM_1, APOSTROPHE = VK_OEM_7, COMMA = VK_OEM_COMMA,
        PERIOD = VK_OEM_PERIOD, SLASH = VK_OEM_2, MINUS = VK_OEM_MINUS,
        EQUALS = VK_OEM_PLUS, GRAVE = VK_OEM_3
    };

    enum class MouseButton : unsigned { LBUTTON, RBUTTON, MBUTTON };
}
