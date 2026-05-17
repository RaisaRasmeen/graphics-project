#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

// === UI DIMENSIONS ===
#define SCREEN_WIDTH 1000   
#define SCREEN_HEIGHT 800
#define ATM_WIDTH 600       
#define ATM_HEIGHT 750

// === ULTRA AESTHETIC NEON FINTECH PALETTE ===
#define C_BG COLOR(15, 15, 22)             
#define C_ATM_BODY COLOR(25, 26, 35)       
#define C_ATM_PANEL COLOR(35, 38, 50)      
#define C_NEON_CYAN COLOR(0, 235, 255)     
#define C_NEON_PINK COLOR(255, 40, 130)    
#define C_NEON_GREEN COLOR(20, 250, 120)   
#define C_SCREEN_BG COLOR(8, 8, 12)        
#define C_BTN_DARK COLOR(20, 22, 30)       
#define C_SLOT COLOR(5, 5, 8)              

// === DATA STRUCTURES ===
struct Account {
    char accountNumber[20];
    char accountHolder[50];
    char pin[10];
    float balance;
    char history[5][50]; 
    int historyCount;
};

// Function prototypes
void drawATMCabinet();
void drawScreen();
void drawKeypad();
void drawSlots();
void clearLCDScreen();
void displayCenterText(const char* message, int colorCode, int yOffset, int size);
void bootAnimation();
void loadingSpinner(const char* text);
void animateCardInsert();
void recordTransaction(const char* type, float amount);

void insertCard();
void enterPIN();
void showMainMenu();
void processWithdrawal();
void processDeposit();
void checkBalance();
void processFastCash();
void changePIN();
void showMiniStatement();
void dispenseCash(float amount);
void ejectCard();

int getMouseInput(int mx, int my);
int getInput();

// Global variables
Account userAccount = { 
    "1234567890", "Raisa Admin", "1234", 5000.00, 
    {"Account Initialized: $5000.00"}, 1 
};
int currentScreen = 0; 
char enteredPIN[10] = "";
int pinAttempts = 0;

int main() {
    initwindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Raisa ATM - Premium Simulation");
    
    bootAnimation(); 
    
    currentScreen = 0;
    setbkcolor(C_BG);
    cleardevice();
    drawATMCabinet();
    
    while (1) {
        switch (currentScreen) {
            case 0: insertCard(); break;
            case 1: enterPIN(); break;
            case 2: showMainMenu(); break;
            case 3: processWithdrawal(); break;
            case 4: processDeposit(); break;
            case 5: checkBalance(); break;
            case 6: processFastCash(); break;
            case 7: changePIN(); break;
            case 8: showMiniStatement(); break;
            case 9: ejectCard(); break;
        }
        Sleep(30); 
    }
    closegraph();
    return 0;
}

// === TRANSACTION ENGINE ===
void recordTransaction(const char* type, float amount) {
    char entry[50];
    if (amount > 0) sprintf(entry, "%s: $%.2f", type, amount);
    else sprintf(entry, "%s", type); 

    for(int i = 4; i > 0; i--) {
        strcpy(userAccount.history[i], userAccount.history[i-1]);
    }
    strcpy(userAccount.history[0], entry);
    if(userAccount.historyCount < 5) userAccount.historyCount++;
}

// === BOOT & LOADING ANIMATIONS ===
void bootAnimation() {
    setbkcolor(C_BG);
    cleardevice();
    int cx = SCREEN_WIDTH / 2;
    int cy = SCREEN_HEIGHT / 2;
    
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 6);
    setcolor(C_NEON_PINK);
    outtextxy(cx - 180, cy - 80, (char*)"RAISA BANK");
    
    setcolor(C_NEON_CYAN);
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
    outtextxy(cx - 90, cy - 10, (char*)"SYSTEM STARTING...");
    
    for(int i = 0; i <= 300; i+=5) {
        setcolor(C_ATM_PANEL); rectangle(cx - 150, cy + 40, cx + 150, cy + 50);
        setfillstyle(SOLID_FILL, C_NEON_PINK); bar(cx - 150, cy + 40, cx - 150 + i, cy + 50);
        Sleep(15);
    }
    Sleep(300);
}

void loadingSpinner(const char* text) {
    clearLCDScreen();
    displayCenterText(text, C_NEON_CYAN, -30, 2);
    
    int cx = SCREEN_WIDTH / 2;
    int cy = (SCREEN_HEIGHT - ATM_HEIGHT) / 2 + 210 + 30; 
    
    for (int angle = 0; angle <= 360 * 2; angle += 20) {
        setcolor(C_SCREEN_BG); circle(cx, cy, 20); 
        setcolor(C_NEON_PINK); setlinestyle(SOLID_LINE, 0, 3);
        arc(cx, cy, angle % 360, (angle + 120) % 360, 20);
        Sleep(25);
    }
}

// === HARDWARE DRAWING ===
void drawATMCabinet() {
    int startX = (SCREEN_WIDTH - ATM_WIDTH) / 2;
    int startY = (SCREEN_HEIGHT - ATM_HEIGHT) / 2;
    
    for(int i=5; i>0; i--) {
        setcolor(COLOR(100/i, 20/i, 60/i)); 
        rectangle(startX - i, startY - i, startX + ATM_WIDTH + i, startY + ATM_HEIGHT + i);
    }
    
    setfillstyle(SOLID_FILL, C_ATM_BODY); bar(startX, startY, startX + ATM_WIDTH, startY + ATM_HEIGHT);
    setfillstyle(SOLID_FILL, C_NEON_PINK); bar(startX, startY, startX + ATM_WIDTH, startY + 8);
    
    setbkcolor(C_ATM_BODY); setcolor(COLOR(255, 255, 255));
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 5);
    outtextxy(startX + 220, startY + 30, (char*)"Raisa");
    setcolor(C_NEON_CYAN); settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 3);
    outtextxy(startX + 380, startY + 45, (char*)"ATM");
    
    drawScreen(); drawKeypad(); drawSlots();
}

void drawScreen() {
    int startX = (SCREEN_WIDTH - ATM_WIDTH) / 2, startY = (SCREEN_HEIGHT - ATM_HEIGHT) / 2;
    int x = startX + 80, y = startY + 100, w = 440, h = 220; 
    
    setfillstyle(SOLID_FILL, C_NEON_CYAN); bar(x - 3, y - 3, x + w + 3, y + h + 3);
    setfillstyle(SOLID_FILL, C_SCREEN_BG); bar(x, y, x + w, y + h);
}

void clearLCDScreen() {
    int startX = (SCREEN_WIDTH - ATM_WIDTH) / 2, startY = (SCREEN_HEIGHT - ATM_HEIGHT) / 2;
    setfillstyle(SOLID_FILL, C_SCREEN_BG);
    bar(startX + 80, startY + 100, startX + 520, startY + 320);
}

void displayCenterText(const char* message, int color, int yOffset, int size) {
    setcolor(color); setbkcolor(C_SCREEN_BG); settextstyle(SANS_SERIF_FONT, HORIZ_DIR, size);
    int textW = textwidth((char*)message);
    int x = (SCREEN_WIDTH - textW) / 2;
    int y = (SCREEN_HEIGHT - ATM_HEIGHT) / 2 + 210 + yOffset - (textheight((char*)message)/2);
    outtextxy(x, y, (char*)message);
}

void drawSlots() {
    int startX = (SCREEN_WIDTH - ATM_WIDTH) / 2, startY = (SCREEN_HEIGHT - ATM_HEIGHT) / 2;
    
    // Card Slot
    int cardX = startX + 430, cardY = startY + 360;
    setfillstyle(SOLID_FILL, C_ATM_PANEL); bar(cardX, cardY, cardX + 90, cardY + 70);
    setfillstyle(SOLID_FILL, C_SLOT); bar(cardX + 10, cardY + 30, cardX + 80, cardY + 40); 
    setcolor(C_NEON_GREEN); rectangle(cardX + 9, cardY + 29, cardX + 81, cardY + 41);
    setbkcolor(C_ATM_BODY); setcolor(C_NEON_CYAN); settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 1);
    outtextxy(cardX + 25, cardY - 20, (char*)"CARD");
    
    // Cash Slot (Pushed further down to Y = 640 to avoid keypad overlap)
    int outX = startX + 130, outY = startY + 640;
    setfillstyle(SOLID_FILL, C_ATM_PANEL); bar(outX, outY, outX + 340, outY + 60);
    setfillstyle(SOLID_FILL, C_SLOT); bar(outX + 20, outY + 25, outX + 320, outY + 35); 
    setcolor(C_NEON_PINK); rectangle(outX + 19, outY + 24, outX + 321, outY + 36); 
    outtextxy(outX + 100, outY - 20, (char*)"CASH DISPENSER");
}

void drawKeypad() {
    int startX = (SCREEN_WIDTH - ATM_WIDTH) / 2, startY = (SCREEN_HEIGHT - ATM_HEIGHT) / 2;
    int padX = startX + 80, padY = startY + 360, kSize = 48, sp = 12;
    char keys[4][3] = {{'1','2','3'}, {'4','5','6'}, {'7','8','9'}, {'*','0','#'}};
    
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            int kx = padX + j * (kSize + sp), ky = padY + i * (kSize + sp);
            setfillstyle(SOLID_FILL, C_BTN_DARK); bar(kx, ky, kx + kSize, ky + kSize);
            setcolor(C_NEON_CYAN); setlinestyle(SOLID_LINE, 0, 1); rectangle(kx, ky, kx + kSize, ky + kSize);
            setbkcolor(C_BTN_DARK); setcolor(COLOR(255,255,255)); settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 3);
            char kc[2] = {keys[i][j], '\0'}; outtextxy(kx + 16, ky + 12, kc);
        }
    }
    
    int fX = startX + 280;
    struct Btn { int y, color; const char* t; };
    Btn fBtns[] = {{padY, C_NEON_GREEN, "ENTER"}, {padY + 60, COLOR(255, 150, 0), "CLEAR"}, {padY + 120, C_NEON_PINK, "CANCEL"}};
    
    for(int i=0; i<3; i++) {
        setfillstyle(SOLID_FILL, fBtns[i].color); bar(fX, fBtns[i].y, fX + 120, fBtns[i].y + 48);
        setbkcolor(fBtns[i].color); setcolor(COLOR(0,0,0)); settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
        outtextxy(fX + 25, fBtns[i].y + 15, (char*)fBtns[i].t);
    }
}

// === INPUT HANDLER ===
int getInput() {
    int startX = (SCREEN_WIDTH - ATM_WIDTH) / 2, startY = (SCREEN_HEIGHT - ATM_HEIGHT) / 2;
    int padX = startX + 80, padY = startY + 360, kSize = 48, sp = 12;
    char keys[4][3] = {{'1','2','3'}, {'4','5','6'}, {'7','8','9'}, {'*','0','#'}};
    
    while (1) {
        if (kbhit()) return getch(); 
        if (ismouseclick(WM_LBUTTONDOWN)) {
            int mx, my; getmouseclick(WM_LBUTTONDOWN, mx, my); 
            for (int i = 0; i < 4; i++) {
                for (int j = 0; j < 3; j++) {
                    int kx = padX + j*(kSize+sp), ky = padY + i*(kSize+sp);
                    if (mx >= kx && mx <= kx+kSize && my >= ky && my <= ky+kSize) return keys[i][j];
                }
            }
            int fX = startX + 280;
            if (mx >= fX && mx <= fX + 120) {
                if (my >= padY && my <= padY + 48) return 13;       
                if (my >= padY + 60 && my <= padY + 108) return 8;  
                if (my >= padY + 120 && my <= padY + 168) return 27; 
            }
        }
        Sleep(20); 
    }
}

// === SCREENS & PROCESSES ===
void insertCard() {
    clearLCDScreen();
    displayCenterText("WELCOME TO RAISA ATM", C_NEON_CYAN, -40, 3);
    displayCenterText("PLEASE INSERT YOUR CARD", COLOR(255,255,255), 10, 2);
    displayCenterText("[ Press ENTER ]", C_NEON_PINK, 50, 2);
    
    int key = getInput(); 
    if (key == 13) { animateCardInsert(); currentScreen = 1; } 
    else if (key == 27) exit(0);
}

void animateCardInsert() {
    int startX = (SCREEN_WIDTH - ATM_WIDTH) / 2, startY = (SCREEN_HEIGHT - ATM_HEIGHT) / 2;
    int cardX = startX + 455, cardY = startY + 300;
    
    for(int i = 0; i < 60; i+=5) {
        setfillstyle(SOLID_FILL, C_ATM_BODY); bar(cardX, cardY - 50, cardX + 40, cardY + 30);
        setfillstyle(SOLID_FILL, COLOR(0, 200, 100)); bar(cardX, cardY + i - 40, cardX + 40, cardY + i);
        setfillstyle(SOLID_FILL, C_ATM_PANEL); bar(startX + 430, startY + 360, startX + 520, startY + 430);
        setfillstyle(SOLID_FILL, C_SLOT); bar(startX + 440, startY + 390, startX + 510, startY + 400);
        setcolor(C_NEON_GREEN); rectangle(startX + 439, startY + 389, startX + 511, startY + 401);
        Sleep(30);
    }
    
    // Clean up the graphical glitch from the card tail
    drawATMCabinet(); 
}

void enterPIN() {
    memset(enteredPIN, 0, sizeof(enteredPIN));
    while (pinAttempts < 3) {
        clearLCDScreen();
        displayCenterText("AUTHENTICATION REQUIRED", C_NEON_PINK, -40, 2);
        displayCenterText("ENTER 4-DIGIT PIN:", COLOR(255,255,255), 0, 2);
        char pinDisplay[20] = "";
        for (int i = 0; i < strlen(enteredPIN); i++) strcat(pinDisplay, "* ");
        for (int i = strlen(enteredPIN); i < 4; i++) strcat(pinDisplay, "_ ");
        displayCenterText(pinDisplay, C_NEON_CYAN, 45, 4);
        
        int key = getInput(); 
        if (key == 13) { 
            loadingSpinner("VERIFYING CREDENTIALS");
            if (strcmp(enteredPIN, userAccount.pin) == 0) {
                clearLCDScreen(); displayCenterText("ACCESS GRANTED", C_NEON_GREEN, 0, 3);
                pinAttempts = 0; Sleep(1000); currentScreen = 2; return;
            } else {
                pinAttempts++; memset(enteredPIN, 0, sizeof(enteredPIN)); clearLCDScreen();
                displayCenterText("ACCESS DENIED", C_NEON_PINK, 0, 3); Sleep(1500);
                if (pinAttempts >= 3) { currentScreen = 9; return; }
            }
        } else if (key >= '0' && key <= '9') {
            if (strlen(enteredPIN) < 4) enteredPIN[strlen(enteredPIN)] = key;
        } else if (key == 8 && strlen(enteredPIN) > 0) enteredPIN[strlen(enteredPIN)-1] = 0;
        else if (key == 27) { currentScreen = 9; return; }
    }
}

void showMainMenu() {
    clearLCDScreen();
    displayCenterText("RAISA DASHBOARD", C_NEON_CYAN, -80, 3);
    
    setbkcolor(C_SCREEN_BG); settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
    int cx = SCREEN_WIDTH / 2;
    int cy = (SCREEN_HEIGHT - ATM_HEIGHT) / 2 + 160;
    
    setcolor(COLOR(255,255,255));
    // Column 1 (Fixed Option 2 missing)
    outtextxy(cx - 180, cy, (char*)"[1] WITHDRAW");
    outtextxy(cx - 180, cy + 35, (char*)"[2] DEPOSIT");
    outtextxy(cx - 180, cy + 70, (char*)"[3] BALANCE");
    // Column 2
    outtextxy(cx + 10, cy, (char*)"[4] FAST CASH");
    outtextxy(cx + 10, cy + 35, (char*)"[5] CHANGE PIN");
    outtextxy(cx + 10, cy + 70, (char*)"[6] HISTORY");
    
    // Bottom Center
    setcolor(C_NEON_PINK);
    outtextxy(cx - 85, cy + 115, (char*)"[7] EJECT CARD");
    
    int key = getInput(); 
    if (key == '1') currentScreen = 3; else if (key == '2') currentScreen = 4;
    else if (key == '3') currentScreen = 5; else if (key == '4') currentScreen = 6;
    else if (key == '5') currentScreen = 7; else if (key == '6') currentScreen = 8;
    else if (key == '7' || key == 27) currentScreen = 9;
}

void processFastCash() {
    clearLCDScreen();
    displayCenterText("FAST CASH MENU", C_NEON_CYAN, -80, 3);
    setbkcolor(C_SCREEN_BG); settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2); setcolor(COLOR(255,255,255));
    int cx = SCREEN_WIDTH / 2, cy = (SCREEN_HEIGHT - ATM_HEIGHT) / 2 + 160;
    
    outtextxy(cx - 120, cy, (char*)"[1] $ 20"); outtextxy(cx + 40, cy, (char*)"[3] $ 100");
    outtextxy(cx - 120, cy + 40, (char*)"[2] $ 50"); outtextxy(cx + 40, cy + 40, (char*)"[4] $ 200");
    setcolor(C_NEON_PINK); outtextxy(cx - 70, cy + 100, (char*)"[ESC] CANCEL");

    int key = getInput();
    float w = 0;
    if (key == '1') w = 20; else if (key == '2') w = 50;
    else if (key == '3') w = 100; else if (key == '4') w = 200;
    else { currentScreen = 2; return; }

    if (w <= userAccount.balance) {
        userAccount.balance -= w; recordTransaction("Fast Cash", w);
        loadingSpinner("AUTHORIZING..."); dispenseCash(w);
    } else {
        clearLCDScreen(); displayCenterText("INSUFFICIENT FUNDS", C_NEON_PINK, 0, 3); Sleep(2000);
    }
    currentScreen = 2;
}

void processWithdrawal() {
    char amt[10] = "";
    while (1) {
        clearLCDScreen();
        displayCenterText("CUSTOM WITHDRAWAL", C_NEON_CYAN, -40, 3);
        displayCenterText("ENTER AMOUNT:", COLOR(255,255,255), 0, 2);
        char dAmt[20] = "$ "; strcat(dAmt, amt); displayCenterText(dAmt, C_NEON_GREEN, 40, 4);
        
        int key = getInput(); 
        if (key == 13 && strlen(amt) > 0) {
            float w = atof(amt);
            if (w > 0 && w <= userAccount.balance) {
                userAccount.balance -= w; recordTransaction("Withdrawal", w);
                loadingSpinner("AUTHORIZING..."); dispenseCash(w); currentScreen = 2; return;
            } else {
                clearLCDScreen(); displayCenterText("INSUFFICIENT FUNDS", C_NEON_PINK, 0, 3); Sleep(2000); currentScreen = 2; return;
            }
        } else if (key >= '0' && key <= '9' && strlen(amt) < 6) amt[strlen(amt)] = key;
        else if (key == 8 && strlen(amt) > 0) amt[strlen(amt) - 1] = 0;
        else if (key == 27) { currentScreen = 2; return; }
    }
}

void processDeposit() {
    char amt[10] = "";
    while (1) {
        clearLCDScreen();
        displayCenterText("CASH DEPOSIT", C_NEON_CYAN, -40, 3);
        displayCenterText("ENTER AMOUNT:", COLOR(255,255,255), 0, 2);
        char dAmt[20] = "$ "; strcat(dAmt, amt); displayCenterText(dAmt, C_NEON_GREEN, 40, 4);
        
        int key = getInput(); 
        if (key == 13 && strlen(amt) > 0) {
            float d = atof(amt); userAccount.balance += d; recordTransaction("Deposit", d);
            loadingSpinner("PROCESSING DEPOSIT");
            clearLCDScreen(); displayCenterText("FUNDS SECURED", C_NEON_GREEN, 0, 3); Sleep(1500); currentScreen = 2; return;
        } else if (key >= '0' && key <= '9' && strlen(amt) < 6) amt[strlen(amt)] = key;
        else if (key == 8 && strlen(amt) > 0) amt[strlen(amt) - 1] = 0;
        else if (key == 27) { currentScreen = 2; return; }
    }
}

void checkBalance() {
    clearLCDScreen();
    displayCenterText("ACCOUNT BALANCE", C_NEON_CYAN, -30, 3);
    char bal[30]; sprintf(bal, "$ %.2f", userAccount.balance);
    displayCenterText(bal, C_NEON_GREEN, 20, 4);
    displayCenterText("Press any button to return", COLOR(150,150,150), 70, 1);
    getInput(); currentScreen = 2;
}

void changePIN() {
    char tempPin[10] = "";
    while (1) {
        clearLCDScreen(); displayCenterText("SET NEW PIN", C_NEON_CYAN, -40, 3);
        displayCenterText("ENTER 4-DIGIT NEW PIN:", COLOR(255,255,255), 0, 2);
        char pinDisplay[20] = "";
        for (int i=0; i<strlen(tempPin); i++) strcat(pinDisplay, "* ");
        for (int i=strlen(tempPin); i<4; i++) strcat(pinDisplay, "_ ");
        displayCenterText(pinDisplay, C_NEON_GREEN, 45, 4);
        
        int key = getInput(); 
        if (key == 13 && strlen(tempPin) == 4) {
            strcpy(userAccount.pin, tempPin); recordTransaction("PIN Changed Successfully", 0);
            loadingSpinner("UPDATING SECURITY"); clearLCDScreen();
            displayCenterText("PIN CHANGED!", C_NEON_GREEN, 0, 3); Sleep(1500); currentScreen = 2; return;
        } else if (key >= '0' && key <= '9' && strlen(tempPin) < 4) tempPin[strlen(tempPin)] = key;
        else if (key == 8 && strlen(tempPin) > 0) tempPin[strlen(tempPin) - 1] = 0;
        else if (key == 27) { currentScreen = 2; return; }
    }
}

void showMiniStatement() {
    clearLCDScreen();
    displayCenterText("RECENT TRANSACTIONS", C_NEON_CYAN, -80, 3);
    setbkcolor(C_SCREEN_BG); settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2); setcolor(COLOR(255,255,255));
    int cx = SCREEN_WIDTH / 2, cy = (SCREEN_HEIGHT - ATM_HEIGHT) / 2 + 150;
    
    if (userAccount.historyCount == 0) outtextxy(cx - 100, cy + 30, (char*)"No recent activity.");
    for (int i = 0; i < userAccount.historyCount; i++) {
        outtextxy(cx - 160, cy + (i * 25), userAccount.history[i]);
    }
    setcolor(COLOR(150,150,150)); outtextxy(cx - 120, cy + 140, (char*)"Press any button to return");
    getInput(); currentScreen = 2;
}

void dispenseCash(float amount) {
    int startX = (SCREEN_WIDTH - ATM_WIDTH) / 2, startY = (SCREEN_HEIGHT - ATM_HEIGHT) / 2;
    int outX = startX + 130, outY = startY + 640;
    
    for (int i = 0; i <= 40; i += 2) {
        setfillstyle(SOLID_FILL, C_SLOT); bar(outX + 20, outY + 25, outX + 320, outY + 35); 
        setfillstyle(SOLID_FILL, COLOR(40, 150, 70)); 
        bar(outX + 50, outY + 25, outX + 290, outY + 25 + i);
        setcolor(COLOR(0,0,0)); rectangle(outX + 50, outY + 25, outX + 290, outY + 25 + i); Sleep(30);
    }
    clearLCDScreen(); displayCenterText("PLEASE TAKE YOUR CASH", C_NEON_GREEN, 0, 3); Sleep(2500);
    setfillstyle(SOLID_FILL, C_SLOT); bar(outX + 20, outY + 25, outX + 320, outY + 70); 
}

void ejectCard() {
    clearLCDScreen();
    displayCenterText("SESSION TERMINATED", C_NEON_PINK, -20, 3);
    displayCenterText("PLEASE TAKE YOUR CARD", COLOR(255,255,255), 30, 2);
    pinAttempts = 0; Sleep(2500); currentScreen = 0;
}