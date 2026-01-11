#include "raylib.h"
#include "seatingmanager.hpp"
#include <vector>
#include <string>
#include <cmath>

enum ScreenState { MENU, SIMULATION };
enum CustomerState { WALKING_IN, SITTING };

struct AnimatedCustomer {
    int id;
    Vector2 position;
    int targetSeatIndex;
    CustomerState state;
    Color shirtColor;
    float walkCycle;
};

void DrawCharacter(Vector2 pos, Color shirt, int id, float cycle, bool isWalking, bool isSitting, bool isBarista = false) {
    float bob = isWalking ? sinf(cycle * 10.0f) * 4.0f : 0;
    float legStretch = isWalking ? sinf(cycle * 10.0f) * 8.0f : 0;

    DrawRectangle(pos.x - 7 + legStretch, pos.y - 5 + bob, 5, isSitting ? 5 : 12, GetColor(0x1a1a1aff)); 
    DrawRectangle(pos.x + 2 - legStretch, pos.y - 5 + bob, 5, isSitting ? 5 : 12, GetColor(0x1a1a1aff)); 
    DrawRectangleRounded({pos.x - 12, pos.y - 35 + bob, 24, 35}, 0.3f, 5, shirt);
    if(isBarista) DrawRectangle(pos.x - 12, pos.y - 20 + bob, 24, 15, GetColor(0x000000AA)); 
    DrawCircle(pos.x, pos.y - 45 + bob, 12, BEIGE);
    DrawCircle(pos.x - 4, pos.y - 47 + bob, 2, BLACK); 
    DrawCircle(pos.x + 4, pos.y - 47 + bob, 2, BLACK);
    if (!isBarista) DrawText(TextFormat("%d", id), pos.x - 5, pos.y - 28 + bob, 12, WHITE);
}

void DrawCoffeeMachine(float x, float y) {
    DrawRectangle(x, y, 50, 70, LIGHTGRAY);
    DrawRectangle(x + 5, y + 10, 40, 25, DARKGRAY); 
    DrawRectangle(x + 5, y + 60, 40, 5, BLACK); 
    float s = sinf(GetTime() * 3.0f) * 4.0f;
    DrawCircle(x + 15, y - 10 + s, 4, GetColor(0xAAAAAA44));
    DrawCircle(x + 35, y - 18 + s, 6, GetColor(0xAAAAAA33));
}

int main() {
    const int screenWidth = 1000;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Roomy Roast");

    InitAudioDevice();      
    Sound ding = LoadSound("ding.wav"); 

    ScreenState currentState = MENU;
    char chairInput[4] = "10"; 
    int letterCount = 2;
    bool pref = true; 
    
    float bubbleTimer = 0.0f;
    bool showBubble = false;

    seatingmanager* manager = nullptr;
    std::vector<AnimatedCustomer> customers;
    int currentID = 1;

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        if (currentState == MENU) {
            int key = GetCharPressed();
            while (key > 0) {
                if ((key >= '0') && (key <= '9') && (letterCount < 2)) {
                    chairInput[letterCount++] = (char)key;
                    chairInput[letterCount] = '\0';
                }
                key = GetCharPressed();
            }
            if (IsKeyPressed(KEY_BACKSPACE) && letterCount > 0) chairInput[--letterCount] = '\0';
            if (IsKeyPressed(KEY_P)) pref = !pref;
            if (IsKeyPressed(KEY_ENTER) && letterCount > 0) {
                manager = new seatingmanager(std::stoi(chairInput), pref);   //send number of chairs and pref to seatingmanager constructor that initializes the max heap
                currentState = SIMULATION;
            }
        } else {
            if (IsKeyPressed(KEY_SPACE) && currentID <= std::stoi(chairInput)) {
                manager->seatcustomer(currentID);  //pops best chair to seat customer
                int assignedSeat = -1;
                for(int i = 0; i < std::stoi(chairInput); i++) {
                    if(manager->customerat(i) == currentID) assignedSeat = i;   //loops through the array to find where customer is sat
                }
                if (assignedSeat != -1) {
                    PlaySound(ding);

                    customers.push_back({ currentID++, {-50, 490}, assignedSeat, WALKING_IN, 
                                          ColorFromHSV(GetRandomValue(0, 360), 0.7f, 0.8f), 0.0f });
                    showBubble = true;
                    bubbleTimer = 1.5f;
                }
            }

            if (showBubble) { bubbleTimer -= GetFrameTime(); if (bubbleTimer <= 0) showBubble = false; }

            float startX = (screenWidth - (std::stoi(chairInput) * 70)) / 2;
            for (auto& c : customers) {
                float targetX = startX + (c.targetSeatIndex * 70) + 20;
                if (c.state == WALKING_IN) {
                    c.walkCycle += GetFrameTime();
                    if (c.position.x < targetX) c.position.x += 4.0f;
                    else { c.state = SITTING; c.position.y = 425; }
                }
            }
            if (IsKeyPressed(KEY_R)) { currentState = MENU; customers.clear(); currentID = 1; delete manager; manager = nullptr; }
        }

        BeginDrawing();
            ClearBackground(GetColor(0x0f172aff)); 

            if (currentState == MENU) {
                DrawText("ROOMY ROAST", 350, 100, 45, GOLD);
                DrawText("Number of Chairs:", 250, 220, 20, LIGHTGRAY);
                DrawRectangle(250, 250, 400, 50, DARKGRAY);
                DrawText(chairInput, 270, 260, 30, YELLOW);
                DrawText("Mode:", 250, 340, 20, LIGHTGRAY);
                DrawText(pref ? "PREFER LEFT" : "PREFER RIGHT", 320, 340, 20, SKYBLUE);
                DrawText("Press [ENTER] to Open Shop", 340, 450, 22, GREEN);
            } 
            else {
                DrawRectangle(0, 450, screenWidth, 150, GetColor(0x1e293bff)); 
                DrawText("ROOMY ROAST", 360, 60, 40, GOLD);
                DrawText("Where there's always space for one more", 320, 110, 18, LIGHTGRAY);

                DrawRectangle(40, 140, 180, 200, GetColor(0x111111ff));
                DrawText("~ MENU ~", 95, 150, 16, GOLD);
                DrawText("Roomy's Special  $4", 55, 175, 12, RAYWHITE);
                DrawText("Binary Brew   $3", 55, 195, 12, RAYWHITE);
                DrawText("Heap Hazelnut $5", 55, 215, 12, RAYWHITE);
                DrawText("Stack Scone   $3", 55, 235, 12, RAYWHITE);
                DrawText("Tree Tea      $2", 55, 255, 12, RAYWHITE);
                DrawText("Leaf Latte    $5", 55, 275, 12, RAYWHITE);

                DrawCoffeeMachine(280, 320);
                DrawCharacter({350, 415}, MAROON, 0, GetTime(), false, false, true); 

                if (showBubble) {
                    DrawRectangleRounded({310, 260, 110, 35}, 0.5f, 5, RAYWHITE);
                    DrawTriangle({360, 295}, {340, 295}, {350, 310}, RAYWHITE);
                    DrawText("Brewing!", 330, 270, 16, DARKGRAY);
                }

                DrawRectangle(0, 400, screenWidth, 100, GetColor(0x451a03ff)); 
                DrawRectangle(0, 390, screenWidth, 15, GetColor(0x78350fff));  

                int n = std::stoi(chairInput);
                float startX = (screenWidth - (n * 70)) / 2;
                for (int i = 0; i < n; i++) {
                    float sX = startX + (i * 70);
                    DrawRectangle(sX + 18, 420, 4, 40, BLACK); 
                    DrawRectangleRounded({sX, 415, 40, 15}, 0.5f, 5, GetColor(0x92400eff)); 
                }

                for (auto& c : customers) {
                    DrawCharacter(c.position, c.shirtColor, c.id, c.walkCycle, (c.state == WALKING_IN), (c.state == SITTING));
                    if (c.state == SITTING) {
                        DrawRectangle(c.position.x + 8, 380, 12, 10, RAYWHITE); 
                        DrawRectangle(c.position.x + 18, 382, 4, 4, RAYWHITE);  
                    }
                }
                DrawText("SPACE: Add | R: Reset", 20, 20, 20, RAYWHITE);
            }
        EndDrawing();
    }

    // --- CLEANUP ---
    UnloadSound(ding);     // Free sound from RAM
    CloseAudioDevice();    // Shutdown audio
    if (manager) delete manager;
    CloseWindow();
    return 0;
}