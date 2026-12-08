/*** MICROSOFT WINDOWS 10 and up                                                ***
 ***     Only in Windows 10 did Microsoft Windows start supporting ANSI/VT100   ***
 ***     escape sequences (like it used to in old DOS days w/ANSI.SYS)          ***
 ***     This file included automatically by the PLATFORM section of tetris.c   ***
 ***/

static DWORD old_cmode = 0;

/* READ A SINGLE KEY
 *     Returns a function number
 */
int ReadKey(void)
{
    if ( !_kbhit() ) { USLEEP(500); return 0; }
    switch(_getch()) {
        case  'q':
        case 0x1b: return(QUIT);
        case  'j': return(DOWN);
        case  'h': return(LEFT);
        case  'l': return(RIGHT);
        case  'p': return(PAUSE);
        case  'z': return(TEST);
        case  ' ': return(ROTATE);
        case  'r': return(REDRAW);
        case 0:     /* old DOS: extended key */
        case 224:   /* Win10: extended key (up/dn/lt/rt) */
            switch(_getch()) {
                case 0x48: return(ROTATE);
                case 0x50: return(DOWN);
                case 0x4b: return(LEFT);
                case 0x4d: return(RIGHT);
                default: break;
            }
            break;
    }
    return(0);
}

// WINDOWS 10: Enable VT100 positioning codes
void InitTerminal(void)
{
    DWORD cmode = ENABLE_VIRTUAL_TERMINAL_PROCESSING    /* vt100 */
                | ENABLE_PROCESSED_OUTPUT;              /* crlf, backspace, etc */
    DWORD input_mode;
    HANDLE hStdout;
    hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
    if (!GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &input_mode)) {
        fprintf(stderr, "not on a console\n");
        exit(1);
    }
    if (!GetConsoleMode(hStdout, &old_cmode) ||
        !SetConsoleMode(hStdout, old_cmode | cmode)) {
        fprintf(stderr, "can't enable VT terminal mode\n");
        exit(1);
    }
}

void EndTerminal(void)
{
    HANDLE hStdout;
    hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
    if (!SetConsoleMode(hStdout, old_cmode)) {
        fprintf(stderr, "can't restore console mode\n");
        exit(1);
    }
}


