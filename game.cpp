//============================================================================
// Name        : RushHour.cpp
// Author      : 
// Version     :
// Copyright   : (c) Reserved
// Description : Basic 2D game...
//============================================================================

#ifndef RushHour_CPP_
#define RushHour_CPP_

#include "util.h"
#include <iostream>
#include <string>
#include <cmath>
#include <ctime>
#include <fstream>
using namespace std;

int width = 1020, height = 840;

struct PlayerScore {
    string name;
    int score;
    string role;
    int count;
};

class Menu {
private:
    PlayerScore leaderboard[10];
    int playerCount;
    int count;
    bool showLeaderboard;
    bool showRoleSelection;
    bool showMainMenu;
    

public:
    Menu() : showLeaderboard(false), count(0), showRoleSelection(false), showMainMenu(true), playerCount(0) {
        loadLeaderboard();
    }
    PlayerScore* getPscore() {
        return leaderboard;
    }
    bool isShowingMainMenu() const { return showMainMenu; }
    bool isShowingRoleSelection() const { return showRoleSelection; }
    bool isShowingLeaderboard() const { return showLeaderboard; }
    
    void printMenuStates() {
        cout << "Main Menu: " << (showMainMenu ? "Visible" : "Hidden") << endl;
        cout << "Role Selection: " << (showRoleSelection ? "Visible" : "Hidden") << endl;
        cout << "Leaderboard: " << (showLeaderboard ? "Visible" : "Hidden") << endl;
    }
    void showMainMenuOnly() {
        showMainMenu = true;
        showRoleSelection = false;
        showLeaderboard = false;
    }
    void showRoleSelectionOnly() {
        showMainMenu = false;
        showRoleSelection = true;
        showLeaderboard = false;
    }
    void showLeaderboardOnly() {
        showMainMenu = false;
        showRoleSelection = false;
        showLeaderboard = true;
    }
    void setCount(int i) {
        playerCount = i;
    }
    void setLeaderBoard(bool m) {
        showLeaderboard = m;
    }
    void SetMenu(bool m) {
        showMainMenu = m;
    }
    void SetRoleMenu(bool m) {
        showRoleSelection = m;
    }
    void loadLeaderboard() {
        ifstream inFile("leaderboard.bin", ios::binary);
        if (!inFile) {
            cerr << "No leaderboard file found. Creating new one.\n";
            return;
        }

        playerCount = 0;
        while (playerCount < 10 && inFile.peek() != EOF) {
            // Read name
            int nameLength;
            inFile.read(reinterpret_cast<char*>(&nameLength), sizeof(int));
            char* nameBuffer = new char[nameLength + 1];
            inFile.read(nameBuffer, nameLength);
            nameBuffer[nameLength] = '\0';
            leaderboard[playerCount].name = nameBuffer;
            delete[] nameBuffer;

            // Read score
            inFile.read(reinterpret_cast<char*>(&leaderboard[playerCount].score), sizeof(int));

            // Read role
            int roleLength;
            inFile.read(reinterpret_cast<char*>(&roleLength), sizeof(int));
            char* roleBuffer = new char[roleLength + 1];
            inFile.read(roleBuffer, roleLength);
            roleBuffer[roleLength] = '\0';
            leaderboard[playerCount].role = roleBuffer;
            delete[] roleBuffer;

            playerCount++;
        }
        inFile.close();
    }

    void saveLeaderboard() {
        ofstream outFile("leaderboard.bin", ios::binary);
        if (!outFile) {
            cerr << "Error opening leaderboard file for writing.\n";
            return;
        }

        for (int i = 0; i < playerCount; i++) {
            // Write name
            int nameLength = leaderboard[i].name.length();
            outFile.write(reinterpret_cast<const char*>(&nameLength), sizeof(nameLength));
            outFile.write(leaderboard[i].name.c_str(), nameLength);
            
            // Write score
            outFile.write(reinterpret_cast<const char*>(&leaderboard[i].score), sizeof(leaderboard[i].score));
            
            // Write role
            int roleLength = leaderboard[i].role.length();
            outFile.write(reinterpret_cast<const char*>(&roleLength), sizeof(roleLength));
            outFile.write(leaderboard[i].role.c_str(), roleLength);
        }
        outFile.close();
    }

    void addScore(const string& name, int score, const string& role) {
        int pos = playerCount;
        for (int i = 0; i < playerCount; i++) {
            if (score > leaderboard[i].score) {
                pos = i;
                break;
            }
        }

        if (pos >= 10) return;

        for (int i = min(playerCount, 9); i > pos; i--) {
            leaderboard[i] = leaderboard[i-1];
        }

        leaderboard[pos].name = name;
        leaderboard[pos].score = score;
        leaderboard[pos].role = role;

        if (playerCount < 10) playerCount++;
        
        saveLeaderboard();  
    }
    void drawMainMenu() {
        DrawRectangle(0, 0, width, height, colors[MAROON]);
        DrawString(width/2 - 50, height - 100, "RUSH HOUR", colors[BLACK]);
        DrawRoundRect(width/2 - 150, height/2 + 50, 300, 60, colors[INDIAN_RED], 15);
        DrawString(width/2 - 73, height/2 + 70, "START GAME", colors[BLACK]);
        DrawRoundRect(width/2 - 150, height/2 - 30, 300, 60, colors[INDIAN_RED], 15);
        DrawString(width/2 - 83, height/2 - 10, "LEADERBOARD", colors[BLACK]);
        DrawRoundRect(width/2 - 150, height/2 - 110, 300, 60, colors[INDIAN_RED], 15);
        DrawString(width/2 - 67, height/2 - 90, "EXIT GAME", colors[BLACK]);
    }

    void drawRoleSelection() {
        DrawRectangle(0, 0, width, height, colors[MAROON]);
        DrawRoundRect(width/2 - 200, height/2 + 50, 400, 100, colors[INDIAN_RED], 15);
        DrawString(width/2 - 80, height/2 + 85, "TAXI DRIVER", colors[BLACK]);
        DrawRoundRect(width/2 - 200, height/2 - 70, 400, 100, colors[INDIAN_RED], 15);
        DrawString(width/2 - 100, height/2 - 25, "DELIVERY DRIVER", colors[BLACK]);
        
    }

    void drawLeaderboard() {
        DrawRectangle(0, 0, width, height, colors[MAROON]);
        DrawString(width/2 - 100, height - 50, "LEADERBOARD", colors[WHITE]);
        DrawString(100, height - 100, "RANK", colors[WHITE]);
        DrawString(200, height - 100, "NAME", colors[WHITE]);
        DrawString(400, height - 100, "SCORE", colors[WHITE]);
        DrawString(600, height - 100, "ROLE", colors[WHITE]);
        for (int i = 0; i < min(playerCount, 10); i++) {
            DrawString(100, height - 150 - i*50, to_string(i+1), colors[WHITE]);
            DrawString(200, height - 150 - i*50, leaderboard[i].name, colors[WHITE]);
            DrawString(400, height - 150 - i*50, to_string(leaderboard[i].score), colors[WHITE]);
            DrawString(600, height - 150 - i*50, leaderboard[i].role, colors[WHITE]);
        }
        DrawRoundRect(width/2 - 100, 50, 200, 60, colors[BLUE], 15);
        DrawString(width/2 - 30, 70, "BACK", colors[WHITE]);
    }

    void draw() {
        if (showMainMenu) drawMainMenu();
        else if (showRoleSelection) drawRoleSelection();
        else if (showLeaderboard) drawLeaderboard();
    }
};

class Location {
    int x;
    int y;
public:
    Location(int x1 = 0, int y1 = 0) : x(x1), y(y1) {}

    int getX() const { return x; }
    int getY() const { return y; }
    void setX(int m) { x = m; }
    void setY(int m) { y = m; }
    void setPosition(int newX, int newY) { x = newX; y = newY; }
};

class FuelStation {
    Location Loc;
public:
    FuelStation(int x = 0, int y = 0) : Loc(x,y) {
    }
    void setLoc(int x, int y) {
        Loc.setX(x);
        Loc.setY(y);
    }
    Location getLoc() const { return Loc; }
    void Draw() const {
        int screenY = 840 - Loc.getY() - 60; 
        DrawRectangle(Loc.getX() + 10, screenY + 5, 40, 30, colors[RED]);
        DrawRectangle(Loc.getX() + 20, screenY + 35, 20, 10, colors[DARK_GREEN]);
        DrawCircle(Loc.getX() + 40, screenY + 40, 4, colors[BLACK]);
        DrawRectangle(Loc.getX() + 15, screenY + 20, 10, 8, colors[SKY_BLUE]);
    }
};

class Passenger {
    Location pickup;
    Location final;
    bool waiting;
    bool completed;
public:
    Passenger(int xi = 0, int yi = 0, int xf = 0, int yf = 0) : pickup(xi, yi), final(xf, yf), waiting(true),completed(false) {}
    Location& getFinal() { return final; }
    Location& getPickupLocation() { return pickup; }
    void setInitial(int x, int y) {
        pickup.setX(x);
        pickup.setY(y);
    }
    void setFinal(int x, int y) {
        final.setX(x);
        final.setY(y);
    }
    bool isWaiting() const { return waiting; }
    bool isCompleted() const { return completed; }
    void setCompleted(bool status) { completed = status; }
    void setWaiting(bool w) { waiting = w; }
    void Draw() const {
        int x = pickup.getX();
        int y = 840 - pickup.getY(); 
        if (waiting) {
            DrawCircle(x+30, y-14 , 10, colors[INDIAN_RED]);
            DrawLine(x+30, y - 24, x+30, y - 40 , 2, colors[INDIAN_RED]);
            DrawLine(x+18, y-25, x + 42, y-25, 2, colors[INDIAN_RED]);
            DrawLine(x+30, y - 39, x + 40, y - 49, 2, colors[INDIAN_RED]);
            DrawLine(x+30, y - 39, x + 20, y - 49, 2, colors[INDIAN_RED]);
            static float pulse = 0.0f;
            pulse += 0.05f;
            float radius = 5 + 2 * sin(pulse);
            DrawCircle(x+30, y - 14, radius, colors[MAROON]);
        }
    }
    

};

class DeliveryPackage {
    Location pickup;
    Location delivery;
    bool waiting; 
    bool completed;
public:
    DeliveryPackage(int xi = 0, int yi = 0, int xf = 0, int yf = 0)
        : pickup(xi, yi),completed(false), delivery(xf, yf), waiting(true) {}
    Location& getDeliveryLocation() { return delivery; }
    Location& getPickupLocation() { return pickup; }
    bool isWaiting() const { return waiting; }
    void setWaiting(bool w) { waiting = w; }
    void setInitial(int x, int y) {
        pickup.setX(x);
        pickup.setY(y);
    }
    void setFinal(int x, int y) {
        delivery.setX(x);
        delivery.setY(y);
    }
    bool isCompleted() const { return completed; }
    void setCompleted(bool status) { completed = status; }
    void Draw() const {
        int x = pickup.getX();
        int y = 840 - pickup.getY(); 
        if (waiting) {
            DrawRectangle(x + 20, y - 40, 20, 20, colors[ORANGE]);
            DrawLine(x + 25, y - 35, x + 35, y - 35, 1, colors[WHITE]);
            DrawLine(x + 25, y - 25, x + 35, y - 25, 1, colors[WHITE]);
            static float pulse = 0.0f;
            pulse += 0.05f;
            float radius = 3 + 1.5f * sin(pulse);
            DrawCircle(x + 30, y - 50, radius, colors[GREEN]);
        }
    }
    
};

class Player {
protected:
    string name;
    string role; 
    int score;
    int earnings;
    float fuel;
    Location destination;
public:
    Player(string p = "", string r = "") 
        : name(p), role(r), score(0), earnings(0), fuel(100.0f) {}
    string getName() const { return name; }
    string getRole() const { return role; }
    int getScore() const { return score; }
    int getEarnings() const { return earnings; }
    float getFuel() const { return fuel; }
    Location getDestination() const { return destination; }
    void setName(string newName) { name = newName; }
    void setRole(string newRole) { role = newRole; }
    void setDestination(Location loc) { destination = loc; }
    void addScore(int points) { score += points; }
    void addEarnings(int amount) { earnings += amount; }
    void consumeFuel(float amount) { fuel = max(0.0f, fuel - amount); }
    void refuel(float amount) { fuel = min(100.0f, fuel + amount); }
};

class Obstacle {
    Location position;
    int width;
    int height;
public:
    Obstacle(int x = 0, int y = 0, int w = 60, int h = 60)
        : position(x, y), width(w), height(h) {}
    const Location& getLocation() const { return position; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    void setLocation(int x, int y) {
        position.setPosition(x, y);
    }
    void Draw() const {
        int screenY = 840 - position.getY() - height;
        DrawRectangle(position.getX(), screenY, width, height, colors[MAROON]);
    }
};

class TaxiDriver : public Player {
private:
    Passenger* currentPassenger;
    bool hasPassenger;
    bool completed;
public:
    TaxiDriver(string name = "") : Player(name, "T"), currentPassenger(nullptr),completed(false), hasPassenger(false) {}
    
    void setPassenger(Passenger& passenger) {
        currentPassenger = &passenger;
        hasPassenger = true;
        passenger.setWaiting(false);
        setDestination(passenger.getFinal());
    }
    
    void dropPassenger() {
    if (hasPassenger && currentPassenger) {
        currentPassenger->setCompleted(true);
        hasPassenger = false;
        addScore(10);
        addEarnings(15);
        consumeFuel(5.0f);
        currentPassenger = nullptr;
        setDestination(Location(0, 0));
    }
    }
    bool hasPassengerInCar() const { return hasPassenger; }
    Passenger* getCurrentPassenger() const { return currentPassenger; }
};

class DeliveryDriver : public Player {
private:
    DeliveryPackage* currentPackage;
    bool hasPackage;
    
public:
    DeliveryDriver(string name = "") : Player(name, "D"), currentPackage(nullptr), hasPackage(false) {}
    
    void pickupPackage(DeliveryPackage& package) {
        currentPackage = &package;
        hasPackage = true;
        package.setWaiting(false);
        setDestination(package.getDeliveryLocation());
    }
    
    
    void deliverPackage() {
        if (hasPackage && currentPackage) {
            currentPackage->setCompleted(true); 
            hasPackage = false;
            addScore(20);
            addEarnings(20);
            consumeFuel(6.0f);
            setDestination(Location(0, 0));
            currentPackage = nullptr;  
        }
    }
    bool hasPackageInCar() const { return hasPackage; }
    DeliveryPackage* getCurrentPackage() const { return currentPackage; }
};

class Board {
public:
    static const int row = 14;
    static const int col = 17;
    static const int obstacleCount = 50;
    int PassengerC;
    int PackageC;
private:
    int grid[row][col];
    Obstacle obstacles[obstacleCount];
    Passenger* passengers;
    DeliveryPackage* packages;
    FuelStation Fstation[2];
public:
    Board() : PassengerC(rand()%4+1), PackageC(rand()%4+1) {
        passengers = new Passenger[PassengerC];
        packages = new DeliveryPackage[PackageC];
    }
    ~Board() {
        delete[] passengers;
        delete[] packages;
    }
    FuelStation* getFuelStations() { 
        return Fstation;
    }
    void resizePassengers(int newSize) {
        delete[] passengers;
        PassengerC = newSize;
        passengers = new Passenger[PassengerC];
    }
    void resizePackages(int newSize) {
        delete[] packages;
        PackageC = newSize;
        packages = new DeliveryPackage[PackageC];
    }
    void DrawObjects() const {
        for (int i = 0; i < obstacleCount; i++) {
            obstacles[i].Draw();
        }
    }
    void DrawPassenger() const {
        for (int i = 0; i < PassengerC; i++) {
            passengers[i].Draw();
        }
    }
    void DrawPackage() const {
        for (int i = 0; i < PackageC; i++) {
            packages[i].Draw();
        }
    }
    void DrawStation(int i) const {
        Fstation[i].Draw();
    }
    bool isObstacleAt(int gridX, int gridY) const {
        if (gridX >= 0 && gridX < col && gridY >= 0 && gridY < row) {
            return grid[gridY][gridX] == 0;
        }
        return false;
    }
    int getCellValue(int r, int c) const {
        if (r >= 0 && r < row && c >= 0 && c < col)
            return grid[r][c];
        return -1;
    }
    void setCellValue(int x, int y, int c) {
        grid[x][y] = c;
    }
    Passenger* getPassengers() { return passengers; }
    int getPassengerCount() const { return PassengerC; }
    Obstacle* getO() { return obstacles; }
    DeliveryPackage* getPackages() { return packages; }
    int getPackageCount() { return PackageC; }
    static int getRowCount() { return row; }
    static int getColCount() { return col; }
    void screenToGrid(int screenX, int screenY, int& gridX, int& gridY) const {
        gridX = screenX / 60;
        gridY = screenY / 60;
    }
};

class Vehicle {
protected:
    Location position;
    int width;
    int height;
    float* color;
public:
    Vehicle(int x, int y, int w, int h, float* c = colors[RED])
        : position(x, y), width(w), height(h), color(c) {}
    Location& getLocation() { return position; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    void setLocation(int x, int y) {
        position.setPosition(x, y);
    }
    void drawCar() const {
        int screenY = 840 - position.getY() - height;
        DrawRectangle(position.getX() + 11, screenY + 16, 28, 22, color);
        DrawRoundRect(position.getX() + 5, screenY + 16, 40, 12, color);
        DrawCircle(position.getX() + 14, screenY + 29, 8, color);
        DrawCircle(position.getX() + 36, screenY + 29, 8, color);
        DrawCircle(position.getX() + 16, screenY + 16, 6, colors[BLACK]);
        DrawCircle(position.getX() + 16, screenY + 16, 3, colors[GRAY]);
        DrawCircle(position.getX() + 36, screenY + 16, 6, colors[BLACK]);
        DrawCircle(position.getX() + 36, screenY + 16, 3, colors[GRAY]);
        DrawRoundRect(position.getX() + 26, screenY + 30, 10, 5, colors[SKY_BLUE]);
        DrawRoundRect(position.getX() + 12, screenY + 30, 10, 5, colors[SKY_BLUE]);
    }
};

class PlayerCar : public Vehicle {
    const int gridSize = 60;
public:
    PlayerCar(int x, int y) : Vehicle(x, y, 50, 50, colors[BLUE]) {
        alignToGrid();
    }
    void alignToGrid() {
        int xAligned = (position.getX() / gridSize) * gridSize + (gridSize - width) / 2;
        int yAligned = (position.getY() / gridSize) * gridSize + (gridSize - height) / 2;
        position.setPosition(xAligned, yAligned);
    }
    void move(int direction) {
        int x = position.getX();
        int y = position.getY();
        switch (direction) {
            case 0: if (x - gridSize >= 0) x -= gridSize; break;
            case 1: if (x + gridSize <= 1020) x += gridSize; break;
            case 2: if (y + gridSize <= 840) y += gridSize; break;
            case 3: if (y - gridSize >= 0) y -= gridSize; break;
        }
        position.setPosition(x, y);
        alignToGrid();
    }
    void draw() { 
        drawCar();
    }
};

class BotCars : public Vehicle {
    const int gridSize = 60;
public:
    BotCars(int x, int y) : Vehicle(x, y, 50, 50, colors[YELLOW]) {
        alignToGrid();
    }
    void alignToGrid() {
        int xAligned = (position.getX() / gridSize) * gridSize + (gridSize - width) / 2;
        int yAligned = (position.getY() / gridSize) * gridSize + (gridSize - height) / 2;
        position.setPosition(xAligned, yAligned);
    }
    void moveCar(int direction) {
        int x = position.getX();
        int y = position.getY();
        
        switch (direction) {
            case 0: if (x - gridSize >= 0) x -= gridSize; break;
            case 1: if (x + gridSize <= 1020) x += gridSize; break;
            case 2: if (y + gridSize <= 840) y += gridSize; break;
            case 3: if (y - gridSize >= 0) y -= gridSize; break;
        }
        position.setPosition(x, y);
        alignToGrid();
    }
};

class GameManager {
private:
    Menu menu;
    Board board;
    PlayerCar playerCar;
    BotCars *botCar[8];
    int Bcount;
    TaxiDriver taxiDriver;
    DeliveryDriver deliveryDriver;
    Player* activePlayer;
    bool gameStart;
    bool gameOver;
    int timee;
public:
    int tc;
    GameManager() : gameStart(false),tc(0),timee(60),Bcount(1), gameOver(false), playerCar(10, 790), taxiDriver(""), deliveryDriver(""), activePlayer(nullptr) {
        string name;
        cout << "Enter player name: ";
        getline(cin, name);
        taxiDriver.setName(name);
        deliveryDriver.setName(name);
        botCar[0] = new BotCars(300,300);
        activePlayer = &taxiDriver; 
        for (int i = 0; i < board.getRowCount(); i++) {
            for (int j = 0; j < board.getColCount(); j++) {
                board.setCellValue(i, j, 1);
            }
        }
        srand(static_cast<unsigned int>(time(0)));
        for (int i = 0; i < board.obstacleCount; i++) {
            int r, c;
            do {
                r = rand() % board.getRowCount();
                c = rand() % board.getColCount();
            } while (board.getCellValue(r, c) != 1 || (r == 0 && c == 0)) ;
            board.setCellValue(r, c, 0);
            board.getO()[i].setLocation(c * 60, r * 60);
        }
        for (int i = 0; i < 2; i++) {
            int fuel_r, fuel_c;
            do {
                fuel_r = rand() % board.getRowCount();
                fuel_c = rand() % board.getColCount();
            } while (board.getCellValue(fuel_r, fuel_c) != 1 || (fuel_r == 0 && fuel_c == 0));
        
            board.setCellValue(fuel_r, fuel_c, 4);
            board.getFuelStations()[i].setLoc(fuel_c * 60, fuel_r * 60);
        }

        board.setCellValue(0,0,1);
    }
    int getTime(){
        return timee;
    }
    void setTime(int m) {
        timee = m;
    }
    bool isTimeUp() {
        return timee <= 0;
    }
    void respawnPassengers() {

    for (int i = 0; i < board.getPassengerCount(); i++) {
        board.getPassengers()[i].setCompleted(false);
        board.getPassengers()[i].setWaiting(true);
      
        int pickup_r, pickup_c;
        do {
            pickup_r = rand() % board.getRowCount();
            pickup_c = rand() % board.getColCount();
        } while (board.getCellValue(pickup_r, pickup_c) != 1 || 
               (pickup_r == 0 && pickup_c == 0));
        
        int dest_r, dest_c;
        do {
            dest_r = rand() % board.getRowCount();
            dest_c = rand() % board.getColCount();
        } while (board.getCellValue(dest_r, dest_c) != 1 || 
               (dest_r == 0 && dest_c == 0));
        
        
        board.getPassengers()[i].setInitial(pickup_c * 60, pickup_r * 60);
        board.getPassengers()[i].setFinal(dest_c * 60, dest_r * 60);
        
    
        board.setCellValue(pickup_r, pickup_c, 2);
        board.setCellValue(dest_r, dest_c, 3);
    }
    }
    void respawnPackages() {
    for (int i = 0; i < board.getPackageCount(); i++) {
        board.getPackages()[i].setCompleted(false);
        board.getPackages()[i].setWaiting(true);
        int pickup_r, pickup_c;
        do {
            pickup_r = rand() % board.getRowCount();
            pickup_c = rand() % board.getColCount();
        } while (board.getCellValue(pickup_r, pickup_c) != 1 || 
               (pickup_r == 0 && pickup_c == 0));
        
        int dest_r, dest_c;
        do {
            dest_r = rand() % board.getRowCount();
            dest_c = rand() % board.getColCount();
        } while (board.getCellValue(dest_r, dest_c) != 1 || 
               (dest_r == 0 && dest_c == 0));

        board.getPackages()[i].setInitial(pickup_c * 60, pickup_r * 60);
        board.getPackages()[i].setFinal(dest_c * 60, dest_r * 60);
        
        // Update grid
        board.setCellValue(pickup_r, pickup_c, 5);
        board.setCellValue(dest_r, dest_c, 6);
    }
    
   }
    void InitializeWithTask(string role) {
        if (role == "D") {
            activePlayer = &deliveryDriver;
            board.resizePassengers(0);
            board.resizePackages(board.getPackageCount());
            for (int i = 0; i < board.getPackageCount(); i++) {
                int pickup_r, pickup_c;
                do {
                    pickup_r = rand() % board.getRowCount();
                    pickup_c = rand() % board.getColCount();
                } while (board.getCellValue(pickup_r, pickup_c) != 1 || (pickup_r == 0 && pickup_c == 0));
                int pickup_x = pickup_c * 60;
                int pickup_y = pickup_r * 60;
                int dest_r, dest_c;
                do {
                    dest_r = rand() % board.getRowCount();
                    dest_c = rand() % board.getColCount();
                } while (board.getCellValue(dest_r, dest_c) != 1 || (pickup_r == 0 && pickup_c == 0));
                int dest_x = dest_c * 60;
                int dest_y = dest_r * 60;
                board.getPackages()[i].setInitial(pickup_x, pickup_y);
                board.getPackages()[i].setFinal(dest_x, dest_y);
                board.setCellValue(pickup_r, pickup_c, 5);
                board.setCellValue(dest_r, dest_c, 6);
            }
        } else if (role == "T") {
            activePlayer = &taxiDriver;
            board.resizePackages(0);
            board.resizePassengers(board.getPassengerCount());
            for (int i = 0; i < board.getPassengerCount(); i++) {
                int pickup_r, pickup_c;
                do {
                    pickup_r = rand() % board.getRowCount();
                    pickup_c = rand() % board.getColCount();
                } while (board.getCellValue(pickup_r, pickup_c) != 1 || (pickup_r == 0 && pickup_c == 0));
                int pickup_x = pickup_c * 60;
                int pickup_y = pickup_r * 60;
                int dest_r, dest_c;
                do {
                    dest_r = rand() % board.getRowCount();
                    dest_c = rand() % board.getColCount();
                } while (board.getCellValue(dest_r, dest_c) != 1 || (pickup_r == 0 && pickup_c == 0));
                int dest_x = dest_c * 60;
                int dest_y = dest_r * 60;
                board.getPassengers()[i].setInitial(pickup_x, pickup_y);
                board.getPassengers()[i].setFinal(dest_x, dest_y);
                board.setCellValue(pickup_r, pickup_c, 2);
                board.setCellValue(dest_r, dest_c, 3);
            }
        }
    }
    void spawnBotCar() {
        if (Bcount >= 8) return;  
        
        int x, y;
        do {
            x = (rand() % board.getColCount()) * 60;
            y = (rand() % board.getRowCount()) * 60;
        } while (board.isObstacleAt(x/60, y/60));
        
        botCar[Bcount] = new BotCars(x, y);
        Bcount++;
    }
    void switchRole(string role) {
    if (role == "D" && activePlayer != &deliveryDriver) {
   
        int score = activePlayer->getScore();
        int earning = activePlayer->getEarnings();
        float fuel = activePlayer->getFuel();
   
        activePlayer = &deliveryDriver;
        
  
        activePlayer->addScore(score - activePlayer->getScore());
        activePlayer->addEarnings(earning - activePlayer->getEarnings());
        activePlayer->refuel(fuel - activePlayer->getFuel());
        
        for (int i = 0; i < board.getRowCount(); i++) {
            for (int j = 0; j < board.getColCount(); j++) {
                if (board.getCellValue(i, j) == 2 || board.getCellValue(i, j) == 3) {
                    board.setCellValue(i, j, 1);
                }
            }
        }
   
        board.resizePackages(rand()%4+1); 
        respawnPackages();
        
    } else if (role == "T" && activePlayer != &taxiDriver) {
        int score = activePlayer->getScore();
        int earning = activePlayer->getEarnings();
        float fuel = activePlayer->getFuel();
        activePlayer = &taxiDriver;

        activePlayer->addScore(score - activePlayer->getScore());
        activePlayer->addEarnings(earning - activePlayer->getEarnings());
        activePlayer->refuel(fuel - activePlayer->getFuel());

        for (int i = 0; i < board.getRowCount(); i++) {
            for (int j = 0; j < board.getColCount(); j++) {
                if (board.getCellValue(i, j) == 5 || board.getCellValue(i, j) == 6) {
                    board.setCellValue(i, j, 1);
                }
            }
        }
       
        board.resizePassengers(rand()%4+1); 
        respawnPassengers();
    }
}
    bool getGame() const { return gameStart; }
    void setGame(bool m) {
        gameStart = m;
    }
    ~GameManager() {
        for (int i = 0; i < Bcount; i++) {
            delete botCar[i];
        }
    }
    int getBotCarCount() const { return Bcount; }
    void startGame() { gameStart = true; }
    Board& getBoard() { return board; }
    Player* getPlayer() { return activePlayer; }
    Menu& getMenu() { return menu; }
    const Board& getBoard() const { return board; }
    PlayerCar& getPlayerCar() { return playerCar; }
    TaxiDriver& getDriver(){
        return taxiDriver;
    }
    DeliveryDriver& getBoy(){
        return deliveryDriver;
    }
    bool isGameOver() const { return gameOver; }
    void setGameOver(bool status) { gameOver = status; }
    BotCars& getBotCar(int index) { return *botCar[index]; }
    bool CheckCollision(int gridX, int gridY, int d) {
        if (d == 0 && gridX - 1 >= 0 && (board.getCellValue(gridY, gridX-1) == 0 ))return false;
        if (d == 1 && gridX + 1 < board.getColCount() && (board.getCellValue(gridY, gridX+1) == 0 )) return false;
        if (d == 2 && gridY + 1 < board.getRowCount() && (board.getCellValue(gridY+1, gridX) == 0 )) return false;
        if (d == 3 && gridY - 1 >= 0 && (board.getCellValue(gridY-1, gridX) == 0 )) return false;
        return true;
    }
    void checkFuelStation(bool refuelRequested) {
    int playerX = playerCar.getLocation().getX();
    int playerY = playerCar.getLocation().getY();
    for (int i = 0; i < 2; i++) {
        int fuelX = board.getFuelStations()[i].getLoc().getX();
        int fuelY = board.getFuelStations()[i].getLoc().getY();
        
        if (abs(playerX - fuelX) <= 60 && abs(playerY - fuelY) <= 60 && refuelRequested) {
            if(activePlayer->getEarnings() >= 10) {
                activePlayer->refuel(50.0f);
                activePlayer->addEarnings(-10);
                cout << "Refueled! Fuel: " << activePlayer->getFuel() << endl;
            }
            break;
        }
    }
}
    void checkPassenger(bool pickup) {
    if (activePlayer->getRole() != "T" || gameOver) return;
    
    TaxiDriver* taxi = static_cast<TaxiDriver*>(activePlayer);
    int playerX = playerCar.getLocation().getX();
    int playerY = playerCar.getLocation().getY();

    if (!taxi->hasPassengerInCar()) {
        // Pick up logic
        for (int i = 0; i < board.getPassengerCount(); i++) {
            Passenger& p = board.getPassengers()[i];
            if (p.isWaiting()) {
                int pickupX = p.getPickupLocation().getX();
                int pickupY = p.getPickupLocation().getY();
                if (abs(playerX - pickupX) <= 60 && abs(playerY - pickupY) <= 60 && pickup) {
                    taxi->setPassenger(p); 
                    board.setCellValue(pickupY / 60, pickupX / 60, 1);
                    break;
                }
            }
        }
    } else {
        // Drop off logic
        int destX = taxi->getCurrentPassenger()->getFinal().getX();
        int destY = taxi->getCurrentPassenger()->getFinal().getY();
        
        if (abs(playerX - destX) <= 60 && abs(playerY - destY) <= 60) {
            taxi->dropPassenger();
            spawnBotCar();
            board.setCellValue(destY / 60, destX / 60, 1);
            menu.addScore(taxi->getName(), taxi->getScore(), taxi->getRole());

            bool allCompleted = true;
            for (int i = 0; i < board.getPassengerCount(); i++) {
                if (!board.getPassengers()[i].isCompleted()) {
                    allCompleted = false;
                    break;
                }
            }

            if (allCompleted && !isTimeUp()) {
                respawnPassengers();
            }
            else if (isTimeUp()) {
                setGameOver(true);
                setGame(false);
                cout << "Time's up! Final Score: " << taxi->getScore() << endl;
            }
        }
    }
}
    void checkPackage(bool pickup) {
    if (activePlayer->getRole() != "D" || gameOver) return;
    
    DeliveryDriver* delivery = static_cast<DeliveryDriver*>(activePlayer);
    int playerX = playerCar.getLocation().getX();
    int playerY = playerCar.getLocation().getY();

    if (!delivery->hasPackageInCar()) {
        // Pick up logic
        for (int i = 0; i < board.getPackageCount(); i++) {
            DeliveryPackage& p = board.getPackages()[i];
            if (p.isWaiting()) {
                int pickupX = p.getPickupLocation().getX();
                int pickupY = p.getPickupLocation().getY();
                if (abs(playerX - pickupX) <= 60 && abs(playerY - pickupY) <= 60 && pickup) {
                    delivery->pickupPackage(p);
                    board.setCellValue(pickupY / 60, pickupX / 60, 1);
                    break;
                }
            }
        }
    } else if (delivery->getCurrentPackage()) {
      
        int destX = delivery->getCurrentPackage()->getDeliveryLocation().getX();
        int destY = delivery->getCurrentPackage()->getDeliveryLocation().getY();
        
        if (abs(playerX - destX) <= 60 && abs(playerY - destY) <= 60) {
            delivery->deliverPackage();
            spawnBotCar();
            board.setCellValue(destY / 60, destX / 60, 1);
            menu.addScore(delivery->getName(), delivery->getScore(), delivery->getRole());

            bool allDelivered = true;
            for (int i = 0; i < board.getPackageCount(); i++) {
                if (!board.getPackages()[i].isCompleted()) {
                    allDelivered = false;
                    break;
                }
            }

            if (allDelivered && !isTimeUp()) {
                respawnPackages();
            }
            else if (isTimeUp()) {
                setGameOver(true);
                setGame(false);
                cout << "Time's up! Final Score: " << delivery->getScore() << endl;
            }
        }
    }
}
  bool CheckCollisionWithBots(int playerGridX, int playerGridY, int direction) {
   
    int nextPlayerX = playerGridX;
    int nextPlayerY = playerGridY;
    
    switch(direction) {
        case 0: nextPlayerX--; break; 
        case 1: nextPlayerX++; break; 
        case 2: nextPlayerY++; break; 
        case 3: nextPlayerY--; break; 
    }

    int playerPixelX = nextPlayerX * 60 + 30;
    int playerPixelY = nextPlayerY * 60 + 30;

    for (int i = 0; i < getBotCarCount(); i++) {
        BotCars& bot = getBotCar(i);

        int botGridX = bot.getLocation().getX() / 60;
        int botGridY = bot.getLocation().getY() / 60;

        int botPixelX = botGridX * 60 + 30;
        int botPixelY = botGridY * 60 + 30;

        if (abs(playerPixelX - botPixelX) < 60 && abs(playerPixelY - botPixelY) < 60) {
            return false;
        }
    }
    return true;
}  
bool checkCollWithPassenger(int playerX, int playerY, int direction) {

    if (activePlayer->getRole() != "T" || !static_cast<TaxiDriver*>(activePlayer)->hasPassengerInCar()) {
        return true;
    }
    int nextX = playerX;
    int nextY = playerY;
    
    switch(direction) {
        case 0: nextX--; break; 
        case 1: nextX++; break; 
        case 2: nextY++; break; 
        case 3: nextY--; break; 
    }
    int pixelX = nextX * 60 + 30;
    int pixelY = nextY * 60 + 30;

    for (int i = 0; i < board.getPassengerCount(); i++) {
        Passenger& p = board.getPassengers()[i];
        if (p.isWaiting()) {
            int passengerX = p.getPickupLocation().getX() + 30;
            int passengerY = p.getPickupLocation().getY() + 30;
            
            // Simple distance check
            if (abs(pixelX - passengerX) < 60 && abs(pixelY - passengerY) < 60) {
                return false;
            }
        }
    }
    return true;
}
   void handleInput(int direction) {
    if (activePlayer->getFuel() <= 0) return;

    int gridX = playerCar.getLocation().getX() / 60;
    int gridY = playerCar.getLocation().getY() / 60;
    
    bool canMove = CheckCollision(gridX, gridY, direction) && 
                  CheckCollisionWithBots(gridX, gridY, direction) && 
                  checkCollWithPassenger(gridX, gridY, direction);
    
    if (canMove) {
        playerCar.move(direction);
        activePlayer->consumeFuel(0.5f);
        cout << "Moved to: (" << gridY << "," << gridX << ")" << endl;
    }
    else {
       
        int currentScore = activePlayer->getScore();
        if(activePlayer->getRole() == "T") {

        if(!CheckCollision(gridX, gridY, direction)) {
            activePlayer->addScore(-3);
            if (activePlayer->getScore() < 0) {
                gameOver = true;
                gameStart = false;
            }
        }
        else if (!CheckCollisionWithBots(gridX, gridY, direction)) {
            activePlayer->addScore(-2);
            if (activePlayer->getScore() < 0) {
                gameOver = true;
                gameStart = false;
            }
        }
        else {
            activePlayer->addScore(-5);
            if (activePlayer->getScore() < 0) {
                gameOver = true;
                gameStart = false;
            }
        }

        
    }
    else {
        if(!CheckCollision(gridX, gridY, direction)) {
            activePlayer->addScore(-4);
            if (activePlayer->getScore() < 0) {
                gameOver = true;
                gameStart = false;
            }
        }
        else if (!CheckCollisionWithBots(gridX, gridY, direction)) {
            activePlayer->addScore(-5);
            if (activePlayer->getScore() < 0) {
                gameOver = true;
                gameStart = false;
            }
        }

        cout << "Collision! Score deducted. New score: " << activePlayer->getScore() << endl;
    }

    }
}   
    void handleKeyPress(unsigned char key) {
        if (key == 'f' || key == 'F') {
            checkFuelStation(true);
        }
    }
};

GameManager game;

void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void GameDisplay() {
    glClearColor(0, 0, 0, 0); 
    glClear(GL_COLOR_BUFFER_BIT);
    if (game.getGame()) {
       
        for (int x = 0; x <= width; x += 60) {
            DrawLine(x, 0, x, height, 1, colors[MAROON]);
        }
        for (int y = 0; y <= height; y += 60) {
            DrawLine(0, y, width, y, 1, colors[MAROON]);
        }

        for (int i = 0; i < 2; i++) 
            game.getBoard().getFuelStations()[i].Draw();
        game.getBoard().DrawObjects();
        
        if (game.getPlayer()->getRole() == "T") {
            game.getBoard().DrawPassenger();
            if (game.getDriver().hasPassengerInCar() && game.getDriver().getCurrentPassenger()) {
                int x = game.getDriver().getCurrentPassenger()->getFinal().getX();
                int y = 840 - game.getDriver().getCurrentPassenger()->getFinal().getY(); 
                static float pulse = 0.0f;
                pulse += 0.05f;

            
                float radius = 10 + sin(pulse) * 2;
                DrawCircle(x + 30, y - 20, radius, colors[CORN_SILK]);

               
                DrawCircle(x + 30, y - 14, 6, colors[RED]);
            }
        } else {
            game.getBoard().DrawPackage();
            if (game.getBoy().hasPackageInCar() && game.getBoy().getCurrentPackage()) {
                int x = game.getBoy().getCurrentPackage()->getDeliveryLocation().getX();
                int y = 840 - game.getBoy().getCurrentPackage()->getDeliveryLocation().getY(); 
                static float pulse = 0.0f;
                pulse += 0.05f;
                float radius = 10 + sin(pulse) * 2;
                DrawCircle(x + 30, y - 20, radius, colors[CORN_SILK]);
                DrawCircle(x + 30, y - 14, 6, colors[RED]);
            }
        }

        game.getPlayerCar().draw();
         for (int i = 0; i < game.getBotCarCount(); i++) {
            game.getBotCar(i).drawCar();
        }

        
        int iconX = 10;
        int iconY = height - 50;
        DrawCircle(iconX + 20, iconY + 20, 20, colors[BLACK]);
        DrawCircle(iconX + 20, iconY + 20, 15, colors[RED]);
        if (game.getPlayer()->getRole() == "T") {
            
            DrawRoundRect(iconX + 12, iconY + 15, 16, 8, colors[YELLOW], 3);
            DrawCircle(iconX + 15, iconY + 20, 3, colors[BLACK]);
            DrawCircle(iconX + 25, iconY + 20, 3, colors[BLACK]);
        } else {
          
            DrawRectangle(iconX + 12, iconY + 12, 16, 12, colors[WHITE]);
            DrawLine(iconX + 12, iconY + 16, iconX + 28, iconY + 16, 2, colors[RED]);
            DrawLine(iconX + 12, iconY + 20, iconX + 28, iconY + 20, 2, colors[RED]);
        }

        
        int startX = 70;
        int spacing = 140;
        int textY = height - 30;

        DrawString(startX, textY, game.getPlayer()->getName(), colors[WHITE]);

        DrawString(startX + spacing, textY, "SCORE: " + to_string(game.getPlayer()->getScore()), colors[WHITE]);
        DrawString(startX + spacing*5+50, textY, "TIME: " + to_string(game.getTime()), colors[WHITE]);
        float fuelPercent = game.getPlayer()->getFuel();
        float* fuelColor = fuelPercent < 20 ? colors[RED] : 
                         fuelPercent < 50 ? colors[ORANGE_RED] : colors[WHITE];
        DrawString(startX + spacing*2, textY, "FUEL: " + to_string(static_cast<int>(fuelPercent)) + "%", fuelColor);

        DrawString(startX + spacing*3 + 70, textY, "$" + to_string(game.getPlayer()->getEarnings()), colors[WHITE]);

        string role = game.getPlayer()->getRole() == "T" ? "Taxi" : "Delivery";
        float* roleColor = game.getPlayer()->getRole() == "T" ? colors[WHITE] : colors[WHITE];
        DrawString(startX + spacing*4+50, textY, role, roleColor);

        if (game.getPlayer()->getFuel() <= 0) {
            DrawString(width/2 - 100, height/2, "OUT OF FUEL! Find a fuel station (Press F)", colors[RED]);
        }
    }
    else if (game.isGameOver()) {
        DrawRectangle(0, 0, width, height, colors[BLACK]);
        DrawString(width/2 - 73, height/2 + 50, "GAME OVER", colors[RED]);
        
        DrawString(width/2 - 70, height/2, 
                 "Final Score: " + to_string(game.getPlayer()->getScore()), 
                 colors[RED]);
        
        DrawRoundRect(width/2 - 100, height/2 - 150, 200, 60, colors[RED], 15);
        DrawString(width/2  -73, height/2 - 130, "MAIN MENU", colors[WHITE]);
    }
    else {
   
        game.getMenu().draw();
    }

    glutSwapBuffers();
}
void NonPrintableKeys(int key, int x, int y) {
    if (game.getGame()) {
        if (key == GLUT_KEY_LEFT) {
            game.handleInput(0);
        } else if (key == GLUT_KEY_RIGHT) {
            game.handleInput(1);
        } else if (key == GLUT_KEY_UP) {
            game.handleInput(3);
        } else if (key == GLUT_KEY_DOWN) {
            game.handleInput(2);
        }
    }
    glutPostRedisplay();
}

void PrintableKeys(unsigned char key, int x, int y) {
    if (key == 27) { /* ESC key handling */ }
    if (game.getGame() && (key == 'b' || key == 'B')) {
        if(game.getPlayerCar().getLocation().getX()/60 == 0 && game.getPlayerCar().getLocation().getY()/60 == 0)
           game.switchRole(game.getPlayer()->getRole() == "T" ? "D" : "T");
    }
    if (game.getGame()) {
        game.handleKeyPress(key);
        if (key == ' ') {
            if (game.getPlayer()->getRole() == "T") {
                game.checkPassenger(true);
            } else {
                game.checkPackage(true);
            }
        }
    }
    glutPostRedisplay();
}

void Timer(int m) {
    if (game.getGame()) {
         game.tc++;
        if (game.tc >= 2) { 
            game.tc = 0;
		    if (game.getTime()>0)
                game.setTime(game.getTime()-1);
            else {
                game.setGame(false);
                game.setGameOver(true);
            }
	    }
        for (int i = 0; i < game.getBotCarCount(); i++) {
            int x = game.getBotCar(i).getLocation().getX()/60;
            int y = game.getBotCar(i).getLocation().getY()/60;
            int direction = rand() % 4;
            if(game.CheckCollision(x, y, direction) && game.checkCollWithPassenger(x,y,direction)) {
                game.getBotCar(i).moveCar(direction);
            }
        }
    }
    glutPostRedisplay();
    glutTimerFunc(500, Timer, 0);
}

void MousePressedAndMoved(int x, int y) {
    glutPostRedisplay();
}

void MouseMoved(int x, int y) {
    glutPostRedisplay();
}

void MouseClicked(int button, int state, int x, int y) {
    if (state == GLUT_DOWN && button == GLUT_LEFT_BUTTON && !game.getGame()) {
        y = height - y;

        if (game.getMenu().isShowingMainMenu()) {
            if (x >= width/2 - 150 && x <= width/2 + 150 && 
                y >= height/2 + 110 && y <= height/2 + 170) {
                game.getMenu().showRoleSelectionOnly();
            } 
            else if (x >= width/2 - 150 && x <= width/2 + 150 && 
                     y >= height/2 + 10 && y <= height/2 + 70) {
                game.getMenu().showLeaderboardOnly();
            } 
            else if (x >= width/2 - 150 && x <= width/2 + 150 && 
                     y >= height/2 - 110 && y <= height/2 ) {
                exit(0);
            }
        } 
        else if (game.getMenu().isShowingRoleSelection()) {
            if (x >= width/2 - 200 && x <= width/2 + 200 && 
                y >= height/2 + 50 && y <= height/2 + 150) {
                game.InitializeWithTask("T");
                game.startGame();
                game.getMenu().showMainMenuOnly();
            } 
            else if (x >= width/2 - 200 && x <= width/2 + 200 && 
                     y >= height/2 - 70 && y <= height/2 + 30) {
                game.InitializeWithTask("D");
                game.startGame();
                game.getMenu().showMainMenuOnly();
            }
        } 
        else if (game.getMenu().isShowingLeaderboard()) {
            if (x >= width/2 - 140 && x <= width/2 + 100 && 
                y >= 30 && y <= 250) {
                game.getMenu().showMainMenuOnly();
            }
        }
        glutPostRedisplay();
    }
}

int main(int argc, char* argv[]) {
    InitRandomizer();
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(50, 50);
    glutInitWindowSize(width, height);
    glutCreateWindow("Rush Hour Game");
    SetCanvasSize(width, height);
    glutDisplayFunc(GameDisplay);
    glutSpecialFunc(NonPrintableKeys);
    glutKeyboardFunc(PrintableKeys);
    glutTimerFunc(1000.0, Timer, 0);
    glutMouseFunc(MouseClicked);
    glutPassiveMotionFunc(MouseMoved);
    glutMotionFunc(MousePressedAndMoved);
    glutMainLoop();
    return 0;
}

#endif /* RushHour_CPP_ */