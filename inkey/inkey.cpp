#include <iostream>
#include <string>
#include <cstdlib>
#include <termios.h>
#include <unistd.h>
#include <poll.h>

// RAII Guard to ensure terminal settings are restored on exit
class RawTerminalGuard {
    struct termios orig_termios;
public:
    RawTerminalGuard() {
        tcgetattr(STDIN_FILENO, &orig_termios);
        struct termios raw = orig_termios;
        raw.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    }
    ~RawTerminalGuard() {
        tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
    }
};

bool read_byte(char& c, int timeout_ms) {
    struct pollfd pfd = { STDIN_FILENO, POLLIN, 0 };
    if (poll(&pfd, 1, timeout_ms) > 0 && (pfd.revents & POLLIN)) {
        return read(STDIN_FILENO, &c, 1) > 0;
    }
    return false;
}

std::string get_key(int timeout_seconds) {
    RawTerminalGuard guard;
    int timeout_ms = (timeout_seconds >= 0) ? timeout_seconds * 1000 : -1;
    char c;

    if (!read_byte(c, timeout_ms)) {
        return ""; // Timeout reached
    }

    if (c == '\r' || c == '\n') return "enter";
    if (c == 8 || c == 127) return "backspace";
    if (c == '\t') return "tab";

    // Escape sequence handling (arrows, page keys, function keys)
    if (c == 27) {
        char seq1;
        if (!read_byte(seq1, 50)) return "esc"; // Standalone ESC keypress

        if (seq1 == '[') {
            char seq2;
            if (!read_byte(seq2, 50)) return "esc";

            if (seq2 >= '0' && seq2 <= '9') {
                char seq3;
                if (!read_byte(seq3, 50)) return "esc";
                
                if (seq3 == '~') {
                    switch (seq2) {
                        case '3': return "del";
                        case '5': return "scrnup";   // Page Up
                        case '6': return "scrndown"; // Page Down
                    }
                } else if (seq2 == '1' || seq2 == '2') {
                    char seq4;
                    if (!read_byte(seq4, 50)) return "esc";
                    if (seq4 == '~') {
                        int code = (seq2 - '0') * 10 + (seq3 - '0');
                        switch (code) {
                            case 11: case 1: return "f1";
                            case 12: case 2: return "f2";
                            case 13: case 3: return "f3";
                            case 14: case 4: return "f4";
                            case 15: return "f5";
                            case 17: return "f6";
                            case 18: return "f7";
                            case 19: return "f8";
                            case 20: return "f9";
                            case 21: return "f10";
                            case 23: return "f11";
                            case 24: return "f12";
                        }
                    }
                }
            }
        } else if (seq1 == 'O') {
            char seq2;
            if (read_byte(seq2, 50)) {
                switch (seq2) {
                    case 'P': return "f1";
                    case 'Q': return "f2";
                    case 'R': return "f3";
                    case 'S': return "f4";
                }
            }
        }
        return "esc";
    }

    return std::string(1, c);
}

int main(int argc, char* argv[]) {
    int timeout = -1;
    if (argc > 1) {
        timeout = std::atoi(argv[1]);
    }

    std::string key = get_key(timeout);
    if (!key.empty()) {
        std::cout << key << std::endl;
        return 0;
    }

    return 1; // Exit with error code on timeout
}