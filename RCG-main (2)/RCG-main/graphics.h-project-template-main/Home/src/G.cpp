#include <graphics.h>
#include <conio.h> // For kbhit()
#include <cmath>   // For sin and cos

// --- BGI Drawing Functions ---

// Note: BGI's coordinate system starts from (0,0) at the top-left corner.
// We will map OpenGL's (-1.0 to 1.0) coordinates to a 640x480 screen.

// Function to draw a simple school bus using BGI
void drawBus(float bus_x_gl, float bus_y_gl)
{
    // Convert from OpenGL-style coordinates to BGI pixel coordinates
    int bus_x = (bus_x_gl + 1.0) * 320;
    int bus_y = (-bus_y_gl + 1.0) * 240;

    // Dimensions in pixels (approximated from GL version)
    int body_w = 160;
    int body_h = 64;
    int wheel_r = 16;

    // Body
    setcolor(YELLOW);
    setfillstyle(SOLID_FILL, YELLOW);
    bar(bus_x - body_w / 2, bus_y - body_h / 2, bus_x + body_w / 2, bus_y + body_h / 2);

    // Top
    bar(bus_x - 74, bus_y - 48, bus_x + 64, bus_y - 32);

    // Windows
    setcolor(LIGHTBLUE);
    setfillstyle(SOLID_FILL, LIGHTBLUE);
    bar(bus_x - 64, bus_y - 25, bus_x - 41, bus_y + 5); // Window 1
    bar(bus_x - 32, bus_y - 25, bus_x - 9, bus_y + 5);  // Window 2
    bar(bus_x, bus_y - 25, bus_x + 54, bus_y + 5);      // Window 3

    // Wheels
    setcolor(DARKGRAY);
    setfillstyle(SOLID_FILL, DARKGRAY);
    fillellipse(bus_x - 48, bus_y + 32, wheel_r, wheel_r);
    fillellipse(bus_x + 48, bus_y + 32, wheel_r, wheel_r);
}

// Function to draw a simple person (child) using BGI
void drawPerson(float child_x_gl, float child_y_gl, int color)
{
    // Convert from OpenGL-style coordinates to BGI pixel coordinates
    int x = (child_x_gl + 1.0) * 320;
    int y = (-child_y_gl + 1.0) * 240;

    // Dimensions in pixels
    int head_r = 13;
    int body_len = 25;
    int arm_len = 16;
    int leg_len = 25;

    // Head
    setcolor(BROWN); // Using a standard color for skin tone
    setfillstyle(SOLID_FILL, BROWN);
    fillellipse(x, y, head_r, head_r);

    // Body (Shirt)
    setcolor(color);
    setlinestyle(SOLID_LINE, 0, THICK_WIDTH);
    line(x, y + head_r, x, y + head_r + body_len);

    // Arms
    line(x, y + head_r + 5, x - arm_len, y + head_r + 15);
    line(x, y + head_r + 5, x + arm_len, y + head_r + 15);

    // Legs
    setcolor(BLUE);
    line(x, y + head_r + body_len, x - 13, y + head_r + body_len + leg_len);
    line(x, y + head_r + body_len, x + 13, y + head_r + body_len + leg_len);

    setlinestyle(SOLID_LINE, 0, NORM_WIDTH); // Reset line style
}

// Function to draw a simple cloud
void drawCloud(int x, int y)
{
    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    fillellipse(x, y, 25, 15);
    fillellipse(x + 20, y - 5, 30, 20);
    fillellipse(x + 45, y, 25, 15);
    fillellipse(x + 20, y + 5, 30, 20);
}

// Function to draw a simple tree
void drawTree(int x, int y)
{
    // Trunk
    setcolor(BROWN);
    setfillstyle(SOLID_FILL, BROWN);
    bar(x - 10, y, x + 10, y + 60);

    // Leaves
    setcolor(GREEN);
    setfillstyle(SOLID_FILL, GREEN);
    fillellipse(x, y, 40, 50);
    fillellipse(x - 20, y - 30, 30, 40);
    fillellipse(x + 20, y - 30, 30, 40);
}

// Function to draw the background using BGI
void drawBackground()
{
    // Sky (top half of the screen)
    setbkcolor(LIGHTBLUE);
    cleardevice(); // Use setbkcolor with cleardevice to set background

    // Sun
    setcolor(YELLOW);
    setfillstyle(SOLID_FILL, YELLOW);
    fillellipse(550, 80, 40, 40);

    // Clouds
    drawCloud(100, 100);
    drawCloud(300, 70);
    drawCloud(450, 120);

    // Grass (bottom half)
    setcolor(GREEN);
    setfillstyle(SOLID_FILL, GREEN);
    bar(0, 240, 639, 479);

    // Trees
    drawTree(500, 260);
    drawTree(100, 300);

    // Road
    setcolor(DARKGRAY);
    setfillstyle(SOLID_FILL, DARKGRAY);
    bar(0, 240 - 64, 639, 240 + 128);

    // Road Line
    setcolor(YELLOW);
    setlinestyle(DASHED_LINE, 0, THICK_WIDTH);
    line(0, 240 + 32, 639, 240 + 32);
    setlinestyle(SOLID_LINE, 0, NORM_WIDTH);

    // Zebra Crossing
    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    for (int i = 250; i < 450; i += 40)
    {
        bar(i, 240, i + 20, 240 + 64);
    }

    // School Building
    setcolor(BROWN);
    setfillstyle(SOLID_FILL, BROWN);
    bar(32, 120, 224, 240);

    // School Roof
    int roof_points[] = {22, 120, 234, 120, 128, 60, 22, 120};
    setcolor(RED);
    setfillstyle(SOLID_FILL, RED);
    fillpoly(4, roof_points);

    // School Windows
    setcolor(CYAN);
    setfillstyle(SOLID_FILL, CYAN);
    bar(50, 150, 90, 180);
    bar(160, 150, 200, 180);

    // School Door
    setcolor(BLACK);
    setfillstyle(SOLID_FILL, BLACK);
    bar(100, 180, 150, 240);
}

// --- Main Function ---

int main()
{
    // Initialize graphics driver and mode
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "C:\\TURBOC3\\BGI");

    // --- Animation Variables (same logic as OpenGL version) ---
    float bus_x = 1.5f;
    float bus_speed = 0.02f; // BGI version needs faster speed
    float child1_y = 0.3f;
    float child2_y = 0.35f;
    float children_speed = 0.015f;
    int animation_state = 0;
    int delay_timer = 0;
    const int WAIT_TIME = 50; // Shorter wait time for BGI delay

    // Main animation loop, runs until a key is pressed
    while (!kbhit())
    {
        // Draw all background and character elements
        drawBackground();
        drawBus(bus_x, -0.1f);
        drawPerson(-0.6f, child1_y, RED);
        drawPerson(-0.7f, child2_y, GREEN);

        // --- State machine for the animation sequence ---
        switch (animation_state)
        {
        case 0: // Bus driving in
            if (bus_x > 0.0f)
            { // Stop closer to the center
                bus_x -= bus_speed;
            }
            else
            {
                animation_state = 1;
                delay_timer = 0;
            }
            break;
        case 1: // Bus stopped, children wait
            if (delay_timer < WAIT_TIME)
            {
                delay_timer++;
            }
            else
            {
                animation_state = 2;
            }
            break;
        case 2: // Children crossing
            if (child1_y > -0.1f)
            {
                child1_y -= children_speed;
                child2_y -= children_speed;
            }
            else
            {
                animation_state = 3;
                delay_timer = 0;
            }
            break;
        case 3: // Children crossed, bus waits
            if (delay_timer < WAIT_TIME)
            {
                delay_timer++;
            }
            else
            {
                animation_state = 4;
            }
            break;
        case 4: // Bus driving away
            if (bus_x > -1.5f)
            {
                bus_x -= bus_speed;
            }
            else
            {
                animation_state = 5;
            }
            break;
        case 5: // Reset animation
            bus_x = 1.5f;
            child1_y = 0.3f;
            child2_y = 0.35f;
            animation_state = 0;
            break;
        }

        // Delay to control animation speed
        delay(30);
    }

    // Wait for a key press before exiting
    getch();
    // Close the graphics mode
    closegraph();

    return 0;
}
