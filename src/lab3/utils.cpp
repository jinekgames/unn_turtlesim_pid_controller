#include "utils.h"

#include <iostream>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/select.h>

class Keyboard {
private:
    struct termios originalTermios;

    void setRawMode() {
        tcgetattr(STDIN_FILENO, &originalTermios);
        struct termios raw = originalTermios;

        // Disable canonical mode (line buffering) and echo [citation:3][citation:7]
        raw.c_lflag &= ~(ICANON | ECHO);
        // Set minimal read: return immediately if any data is available
        raw.c_cc[VMIN] = 0;
        raw.c_cc[VTIME] = 0;

        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    }

    void restoreMode() {
        tcsetattr(STDIN_FILENO, TCSANOW, &originalTermios);
    }

    bool keyPressed() {
        struct timeval tv = {0, 0};
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(STDIN_FILENO, &fds);
        return select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0;
    }

public:
    Keyboard() {
        setRawMode();
    }

    ~Keyboard() {
        restoreMode();
    }

    // Returns the next character in the buffer, or 0 if none
    char readChar() {
        if (!keyPressed()) return 0;
        char c;
        read(STDIN_FILENO, &c, 1);
        return c;
    }

    KeyState getWASDState() {
        KeyState state;

        // Read all pending keys and track WASD state
        while (true) {
            char c = readChar();
            if (c == 0) break;

            switch (c) {
                case 'w': case 'W': state.w = true; break;
                case 'a': case 'A': state.a = true; break;
                case 's': case 'S': state.s = true; break;
                case 'd': case 'D': state.d = true; break;
            }
        }

        return state;
    }
};

KeyState ReadKeyInput()
{
    static Keyboard kb;
    return kb.getWASDState();
}

