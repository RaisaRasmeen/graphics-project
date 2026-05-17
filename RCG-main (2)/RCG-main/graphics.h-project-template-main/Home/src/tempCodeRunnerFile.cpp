// project_final.cpp
// Enhanced visuals for Eco Commute Race using WinBGIm (graphics.h).
// Compile example (PowerShell):
// g++ project_final.cpp -o project_final -lbgi -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32
//
// Tested conceptually for WinBGIm usage. Keep graphics.h + libbgi installed.

#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

// Screen size
const int W = 1280;
const int H = 720;

// Utility: clamp
int clampi(int v, int a, int b) { if (v < a) return a; if (v > b) return b; return v; }

// ---------- Background / Environment ----------
void drawSky(int cloudOffset) {
    // soft sky (single fill - WinBGIm lacks true gradients typically)
    setfillstyle(SOLID_FILL, COLOR(180, 230, 255));
    bar(0, 0, W, H/2);

    // sun (with glow rings)
    int sx = W - 140, sy = 90;
    for (int r = 60; r >= 18; r -= 12) {
        int col = clampi(255 - (60 - r) * 2, 200, 255);
        setfillstyle(SOLID_FILL, COLOR(col, col-20, 80));
        fillellipse(sx, sy, r, r);
    }
    setfillstyle(SOLID_FILL, YELLOW);
    fillellipse(sx, sy, 16, 16);

    // parallax clouds
    setfillstyle(SOLID_FILL, WHITE);
    int cx1 = (cloudOffset % (W + 400)) - 150;
    int cx2 = ((cloudOffset*3/4 + 400) % (W + 400)) - 200;
    int cx3 = ((cloudOffset + 800) % (W + 400)) - 120;
    // cloud 1
    fillellipse(cx1, 100, 48, 30);
    fillellipse(cx1+38, 92, 58, 36);
    fillellipse(cx1+82, 104, 44, 28);
    // cloud 2
    fillellipse(cx2, 60, 40, 26);
    fillellipse(cx2+32, 54, 54, 32);
    fillellipse(cx2+68, 64, 36, 22);
    // cloud 3
    fillellipse(cx3, 140, 46, 28);
    fillellipse(cx3+36, 132, 56, 34);
    fillellipse(cx3+78, 142, 40, 24);
}

// decorative tree (simple) - repeated across horizon
void drawTree(int tx, int ty, int scale) {
    // trunk
    setfillstyle(SOLID_FILL, COLOR(80, 50, 20));
    bar(tx - 4*scale, ty, tx + 4*scale, ty + 18*scale);
    // layered leaves (ellipses)
    setfillstyle(SOLID_FILL, COLOR(30,120,40));
    fillellipse(tx, ty - 6*scale, 18*scale, 12*scale);
    fillellipse(tx - 10*scale, ty + 4*scale, 14*scale, 10*scale);
    fillellipse(tx + 10*scale, ty + 4*scale, 14*scale, 10*scale);
}

// lamppost with light (for later night / glow effect)
void drawLamppost(int lx, int ly) {
    setcolor(COLOR(100,100,100));
    setlinestyle(SOLID_LINE, 0, 2);
    line(lx, ly, lx, ly - 80);
    setfillstyle(SOLID_FILL, COLOR(220,220,200));
    fillellipse(lx + 8, ly - 78, 10, 8);
}

// ---------- Road and Decorations ----------
void drawRoad(int finishX) {
    // grass strip
    setfillstyle(SOLID_FILL, COLOR(90, 170, 90));
    bar(0, 260, W, 300);

    // scenic trees & lampposts (background)
    for (int tx = 60; tx < W; tx += 220) {
        drawTree(tx + (tx%2==0?15:-10), 238, 1);
    }
    for (int lp = 160; lp < W; lp += 260) {
        drawLamppost(lp, 300);
    }

    // road base
    setfillstyle(SOLID_FILL, COLOR(54, 57, 63)); // dark asphalt
    bar(0, 300, W, 520);

    // painted stripes (dashed middle lines) - using lighter gray
    setcolor(COLOR(200,200,200));
    int laneY = 360;
    for (int x = 0; x < W; x += 40) {
        line(x, laneY, x + 18, laneY);
    }
    laneY = 420;
    for (int x = 0; x < W; x += 40) {
        line(x, laneY, x + 18, laneY);
    }

    // side markings
    setcolor(WHITE);
    rectangle(8, 308, W-8, 516);

    // finish stripes (checkered vertical)
    for (int i = 0; i < 14; i++) {
        int left = finishX + (i % 2 == 0 ? 0 : 16);
        setfillstyle(SOLID_FILL, (i%2==0)?WHITE:BLACK);
        bar(finishX, 280 + i * 12, finishX + 16, 280 + i * 12 + 8);
    }

    // subtle road reflection band
    setfillstyle(SOLID_FILL, COLOR(80,80,90));
    bar(0, 480, W, 490);
}

// ---------- Vehicles & Cyclist (detailed) ----------

// helper: rounded rectangle body (approx)
void drawRoundedBody(int x, int y, int w, int h, int bodyCol, int edgeCol) {
    setfillstyle(SOLID_FILL, bodyCol);
    bar(x+6, y, x + w - 6, y + h);
    fillellipse(x+6, y + h/2, 6, h/2);
    fillellipse(x + w - 6, y + h/2, 6, h/2);
    // outline
    setcolor(edgeCol);
    rectangle(x, y, x + w, y + h);
}

// Main car: richer design, reflections, headlight glow
void drawMainCarDetailed(int x, int y, int wheelSpin, int carColorPrimary) {
    // shadow under car
    setfillstyle(SOLID_FILL, COLOR(30,30,30));
    fillellipse(x + 40, y + 44, 70, 12);

    // main layered body (two-tone)
    int bodyPrimary = carColorPrimary;
    int bodySecondary = COLOR(20,120,200); // fallback bluish for roof
    drawRoundedBody(x, y, 100, 36, bodyPrimary, BLACK);

    // roof (contrast)
    setfillstyle(SOLID_FILL, bodySecondary);
    rectangle(x + 14, y - 12, x + 66, y + 18);
    floodfill(x + 16, y - 6, bodySecondary);

    // windows (glass with slight tint)
    setfillstyle(SOLID_FILL, COLOR(170,230,255));
    bar(x + 20, y - 8, x + 40, y + 10);
    bar(x + 44, y - 8, x + 62, y + 10);

    // chrome trim highlight (thin line)
    setcolor(COLOR(220,220,220));
    line(x + 6, y + 6, x + 94, y + 6);

    // door lines
    setcolor(COLOR(40,40,40));
    line(x + 42, y + 2, x + 42, y + 30);
    line(x + 70, y + 2, x + 70, y + 30);

    // wheels with alloy look
    int wx1 = x + 22, wx2 = x + 78, wy = y + 38;
    // rims (outer)
    setfillstyle(SOLID_FILL, BLACK);
    fillellipse(wx1, wy, 12, 12);
    fillellipse(wx2, wy, 12, 12);
    // alloy hub (rotating)
    setfillstyle(SOLID_FILL, COLOR(200,200,200));
    fillellipse(wx1, wy, 6, 6);
    fillellipse(wx2, wy, 6, 6);
    // spokes (animated)
    setcolor(BLACK);
    for (int s = 0; s < 6; s++) {
        double ang = wheelSpin * 0.18 + s * (M_PI * 2 / 6);
        int sx = wx1 + (int)(cos(ang) * 6);
        int sy = wy + (int)(sin(ang) * 6);
        line(wx1, wy, sx, sy);
        int sx2 = wx2 + (int)(cos(ang) * 6);
        int sy2 = wy + (int)(sin(ang) * 6);
        line(wx2, wy, sx2, sy2);
    }

    // headlights (glow)
    setfillstyle(SOLID_FILL, COLOR(255,240,180));
    fillellipse(x + 96, y + 10, 8, 8);
    // small beam - draw a faint triangle/arc
    setcolor(COLOR(255,240,200));
    int bx1 = x + 100, by1 = y + 12;
    line(bx1, by1, bx1 + 28, by1 - 8);
    line(bx1, by1+2, bx1 + 28, by1 + 6);

    // tail light
    setfillstyle(SOLID_FILL, COLOR(220,40,40));
    fillellipse(x + 6, y + 12, 6, 6);

    // small brand badge / grille using lines
    setcolor(COLOR(120,120,120));
    for (int i = 0; i < 3; i++) line(x + 84, y + 22 + i, x + 92, y + 22 + i);
}

// Opposite-direction car (left-facing) - decorative
void drawOppCarDetailed(int x, int y, int colorIdx, int wheelSpin) {
    // choose a nicer palette sequence
    int pal[6] = { COLOR(200,40,40), COLOR(20,120,200), COLOR(200,120,30), COLOR(120,200,40), COLOR(150,60,180), COLOR(200,80,120) };
    int bodyCol = pal[colorIdx % 6];

    // shadow
    setfillstyle(SOLID_FILL, COLOR(20,20,20));
    fillellipse(x + 35, y + 36, 60, 10);

    // body
    drawRoundedBody(x, y, 88, 30, bodyCol, BLACK);
    // roof & windows
    setfillstyle(SOLID_FILL, COLOR(180,230,255));
    bar(x + 10, y - 8, x + 42, y + 8);
    bar(x + 46, y - 8, x + 64, y + 8);

    // wheels
    int wx1 = x + 14, wx2 = x + 56, wy = y + 28;
    setfillstyle(SOLID_FILL, BLACK);
    fillellipse(wx1, wy, 10, 10);
    fillellipse(wx2, wy, 10, 10);
    setfillstyle(SOLID_FILL, COLOR(220,220,220));
    fillellipse(wx1, wy, 4, 4);
    fillellipse(wx2, wy, 4, 4);
    // spokes simple
    setcolor(BLACK);
    for (int s = 0; s < 5; s++) {
        double ang = wheelSpin * 0.2 + s * (M_PI * 2 / 5);
        int sx = wx1 + (int)(cos(ang) * 4);
        int sy = wy + (int)(sin(ang) * 4);
        line(wx1, wy, sx, sy);
        int sx2 = wx2 + (int)(cos(ang) * 4);
        int sy2 = wy + (int)(sin(ang) * 4);
        line(wx2, wy, sx2, sy2);
    }

    // headlight (facing left)
    setfillstyle(SOLID_FILL, COLOR(255,240,200));
    fillellipse(x + 2, y + 8, 6, 6);
}

// Cyclist (more detailed): moving legs, helmet, frame
void drawCyclistDetailed(int x, int y, int frame) {
    // wheels
    int r = 14;
    int wx1 = x, wx2 = x + 38, wy = y + 16;
    // wheel rims
    setfillstyle(SOLID_FILL, BLACK);
    circle(wx1, wy, r);
    circle(wx2, wy, r);
    floodfill(wx1, wy, BLACK);
    floodfill(wx2, wy, BLACK);
    // spokes animated
    setcolor(COLOR(200,200,200));
    for (int a = 0; a < 10; a++) {
        double ang = frame * 0.4 + a * (M_PI*2/10);
        int sx = wx1 + (int)(cos(ang) * (r-4));
        int sy = wy + (int)(sin(ang) * (r-4));
        line(wx1, wy, sx, sy);
        int sx2 = wx2 + (int)(cos(ang) * (r-4));
        int sy2 = wy + (int)(sin(ang) * (r-4));
        line(wx2, wy, sx2, sy2);
    }

    // frame (triangle)
    setcolor(COLOR(180,40,80));
    setlinestyle(SOLID_LINE, 0, 2);
    line(wx1, wy, x + 20, y - 8);
    line(x + 20, y - 8, wx2, wy);
    line(wx1, wy, wx2, wy);

    // seat, handlebar
    setcolor(COLOR(40,40,40));
    line(x + 18, y - 8, x + 12, y - 2); // seat post
    line(x + 22, y - 8, x + 34, y - 12); // handlebar stem
    line(x + 34, y - 12, x + 28, y - 14); // handlebar

    // rider body (simple head + torso + animated legs)
    // head
    setfillstyle(SOLID_FILL, COLOR(255,220,180));
    circle(x + 18, y - 22, 6);
    floodfill(x + 18, y - 22, COLOR(255,220,180));
    // helmet
    setfillstyle(SOLID_FILL, COLOR(30,120,200));
    fillellipse(x + 18, y - 24, 8, 5);

    // torso
    setcolor(COLOR(10,100,160));
    line(x + 18, y - 18, x + 18, y - 6);

    // animated legs: two segments per leg
    double phase = (frame % 40) / 40.0;
    double angleLeft = sin(phase * 2 * M_PI) * 0.9 - 0.3;
    double angleRight = sin((phase + 0.5) * 2 * M_PI) * 0.9 + 0.3;

    // left leg (hip at torso bottom)
    int hipx = x + 18, hipy = y - 6;
    int kneeLx = hipx + (int)(cos(angleLeft) * 12);
    int kneeLy = hipy + (int)(sin(angleLeft) * 12);
    int footLx = kneeLx + (int)(cos(angleLeft + 0.6) * 14);
    int footLy = kneeLy + (int)(sin(angleLeft + 0.6) * 14);
    setcolor(COLOR(50,50,50));
    line(hipx, hipy, kneeLx, kneeLy);
    line(kneeLx, kneeLy, footLx, footLy);

    // right leg
    int kneeRx = hipx + (int)(cos(angleRight) * 12);
    int kneeRy = hipy + (int)(sin(angleRight) * 12);
    int footRx = kneeRx + (int)(cos(angleRight + 0.6) * 14);
    int footRy = kneeRy + (int)(sin(angleRight + 0.6) * 14);
    line(hipx, hipy, kneeRx, kneeRy);
    line(kneeRx, kneeRy, footRx, footRy);

    // small pedal links (connect foot to wheel hub)
    setcolor(COLOR(120,120,120));
    line(footLx, footLy, wx1, wy);
    line(footRx, footRy, wx2, wy);
}

// centered text helper (casts to char* to avoid warnings)
void drawCenteredBig(const char *s, int size, int y, int color) {
    settextstyle(DEFAULT_FONT, 0, size);
    setcolor(color);
    int tw = textwidth((char*)s);
    outtextxy((W - tw)/2, y, (char*)s);
}

// ---------- Main (keeps original logic) ----------
int main() {
    initwindow(W, H, (char*)"Eco Commute Race - Enhanced Graphics");

    // double buffering pages
    int active = 0;
    int visual = 1;
    setactivepage(active);
    setvisualpage(active);

    srand((unsigned)time(NULL));

    int finishX = W - 140;

    // Starting positions (main racers)
    float carX = 80.0f, carY = 320.0f;
    float cycleX = 40.0f, cycleY = 410.0f;

    // Speeds
    float cycleSpeed = 3.4f;
    float carSpeedBase = 6.8f;
    float carSpeed = carSpeedBase;

    // Opposite-direction cars
    struct OppCar { float x; float y; float speed; int colorIdx; bool active; };
    const int OPP_COUNT = 5;
    OppCar opp[OPP_COUNT];
    for (int i = 0; i < OPP_COUNT; i++) {
        opp[i].x = W + i * 240 + 100;
        opp[i].y = 336;
        opp[i].speed = 2.6f + (rand()%40)/50.0f;
        opp[i].colorIdx = i;
        opp[i].active = true;
    }

    int cloudOffset = 0;

    // Countdown
    for (int cn = 5; cn >= 1; cn--) {
        setactivepage(active);
        cleardevice();
        drawSky(cloudOffset);
        drawRoad(finishX);
        char num[8];
        sprintf(num, "%d", cn);
        drawCenteredBig(num, 8, H/2 - 80, WHITE);
        drawCenteredBig("Get Ready", 3, H/2 + 60, WHITE);
        setvisualpage(active);
        delay(900);
        cloudOffset += 40;
    }
    // GO!

 // GO! (No Flicker Version)
setactivepage(active);

// ❌ remove cleardevice() — no screen wipe
// Just redraw static parts once
int frame = 0;
if (frame== 0) { // optional, or run before loop
    drawSky(cloudOffset);
    drawRoad(finishX);
}

drawCenteredBig("GO!", 10, H/2 - 80, YELLOW);
setvisualpage(active);
delay(600);


    // Race state
    bool carPaused = false;
    int carPauseTimer = 0;
    bool finished = false;
    int frames = 0;
    float pollution = 0.0f;
    int wheelSpin = 0;

    float cyclistFinishTime = -1.0f;
    float carFinishTime = -1.0f;
    bool cycleFinished = false;
    bool mainCarFinished = false;

    // Main loop (same logic)
    while (!finished) {
        setactivepage(active);
        cleardevice();

        // Background + road
        drawSky(cloudOffset);
        drawRoad(finishX);

        // parallax background movement
        cloudOffset += 2;
        if (cloudOffset > W + 500) cloudOffset = 0;

        // update opposite cars
        for (int i = 0; i < OPP_COUNT; i++) {
            if (!opp[i].active) continue;
            opp[i].x -= opp[i].speed;
            if (opp[i].x + 120 < -60) {
                opp[i].x = W + rand()%300 + 140;
                opp[i].speed = 2.6f + (rand()%40)/50.0f;
                opp[i].active = true;
            }
        }

        // Determine blocking
        bool blocked = false;
        for (int i = 0; i < OPP_COUNT; i++) {
            if (opp[i].active) {
                if ((opp[i].x < carX + 200) && (opp[i].x > carX - 40)) {
                    blocked = true;
                    break;
                }
            }
        }

        if (blocked) {
            carPaused = true;
            carPauseTimer = 8 + rand()%18;
        }

        if (carPaused) {
            carPauseTimer--;
            if (carPauseTimer <= 0) carPaused = false;
            carSpeed = 0.0f;
            pollution += 0.4f;
        } else {
            carSpeed = carSpeedBase;
            carX += carSpeed;
            pollution += 0.9f;
        }

        // cyclist steady
        cycleX += cycleSpeed;

        // draw opposite cars (right->left)
        for (int i = 0; i < OPP_COUNT; i++) {
            if (opp[i].active) drawOppCarDetailed((int)opp[i].x, (int)opp[i].y, opp[i].colorIdx, wheelSpin);
        }

        // draw main car and cyclist (detailed)
        drawMainCarDetailed((int)carX, (int)carY, wheelSpin, COLOR(20,120,200));
        drawCyclistDetailed((int)cycleX, (int)cycleY - 20, frames);

        // HUD : boxed panel
        setfillstyle(SOLID_FILL, COLOR(20,20,30));
        bar(14, 10, 360, 58);
        setcolor(WHITE);
        settextstyle(DEFAULT_FONT, 0, 2);
        char buf[120];
        sprintf(buf, "Time: %d s   Pollution: %.1f", frames / 25, pollution);
        outtextxy(24, 18, buf);
        outtextxy(W - 380, 18, (char*)"Goal: Reach the checkered finish");

        // traffic indicator
        if (carPaused) {
            settextstyle(DEFAULT_FONT, 0, 2);
            setcolor(COLOR(220,50,50));
            outtextxy((int)carX, (int)carY - 32, (char*)"TRAFFIC");
        }

        // small animated finish flag near finishX (simple waving)
        int flagBaseY = 260;
        int poleX = finishX + 36;
        setcolor(COLOR(160,160,160));
        line(poleX, flagBaseY, poleX, flagBaseY - 72);
        // flag cloth (wave using sin)
        int wavePhase = frames % 40;
        int fx = poleX + 6;
        int fy = flagBaseY - 68;
        setfillstyle(SOLID_FILL, COLOR(230,20,60));
        int px1 = fx + 0, py1 = fy;
        int px2 = fx + 36 + (int)(sin(wavePhase * 0.25) * 6), py2 = fy + 6;
        int px3 = fx + 0, py3 = fy + 12;
        int poly[8] = {px1,py1, px2,py2, px2,py2+6, px3,py3};
        setcolor(BLACK);
   fillpoly(4, poly);


        // swap pages
        setvisualpage(active);

        frames++;
        wheelSpin++;
        if (wheelSpin > 100000) wheelSpin = 0;

        // frame rate
        delay(35);

        // finishes
        if (!cycleFinished && cycleX + 50 >= finishX) {
            cycleFinished = true;
            cyclistFinishTime = frames / 25.0f;
        }
        if (!mainCarFinished && carX + 100 >= finishX) {
            mainCarFinished = true;
            carFinishTime = frames / 25.0f;
        }

        // ensure cyclist visually wins
        if (cycleFinished && !mainCarFinished) {
            carSpeedBase = 1.2f;
        }

        if ((cycleFinished && mainCarFinished) || (cycleFinished && (carX + 100 < cycleX + 20))) {
            finished = true;
        }
    } // end loop

    // result screen (overlay)
    setactivepage(active);
    setfillstyle(SOLID_FILL, BLACK);
    bar(0, 0, W, H);
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, 0, 4);

    drawCenteredBig("WINNER: CYCLIST 🚴‍♂️", 6, H/2 - 120, WHITE);

    char res1[120];
    sprintf(res1, "Cyclist time: %.2f s", cyclistFinishTime);
    outtextxy(W/2 - textwidth(res1)/2, H/2 - 20, res1);

    char res2[120];
    sprintf(res2, "Car time:     %.2f s", carFinishTime);
    outtextxy(W/2 - textwidth(res2)/2, H/2 + 30, res2);

    char res3[160];
    sprintf(res3, "Pollution accumulated (arb): %.1f", pollution);
    outtextxy(W/2 - textwidth(res3)/2, H/2 + 80, res3);

    char res4[200];
    sprintf(res4, "Press any key to exit");
    outtextxy(W/2 - textwidth(res4)/2, H/2 + 140, res4);

    setvisualpage(active);
    getch();
    closegraph();

    return 0;
}
