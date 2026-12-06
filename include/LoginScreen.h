#pragma once
#include <string>
#include "raylib.h"
#include <cmath>
#include <fstream>

class LoginScreen
{
private:
    float width;
    float height;
    std::string username;
    std::string password;
    bool usernameActive, passwordActive;
    bool loginSuccessful, registrationSuccessful;
    bool isLoginMode;
    Texture2D background_texture;
    int panelWidth;
    int panelHeight;
    int panelX;
    int panelY;
    int inputWidth;
    int inputHeight;
    int usernameInputX;
    int passwordInputX;
    int usernameInputY;
    int passwordInputY;
    int buttonWidth;
    int buttonHeight;
    int buttonX;
    int buttonY;
    int switchTextWidth;
    int switchTextX;
    int switchTextY;
    std::string message;
    Color messageColor;

    std::string confirmPassword;

    bool confirmPasswordActive = false;

    int confirmPasswordInputX;
    int confirmPasswordInputY;

public:
    // Contructor
    LoginScreen(const std::string &path, float width_arg, float height_arg);

    // AVOID COPYING OF OBJECT USING COPY CONCTRUCTOR AND COPY ASSIGNMENT OPERATOR
    LoginScreen(const LoginScreen &) = delete;
    LoginScreen &operator=(const LoginScreen &) = delete;

    // HANDLE THE USERNAME AND PASSWORD INPUT
    void handleInput();

    // DRAW THE LOGINSCREEN
    void draw() const;

    // CHECKS WHETHER USERNAME AND PASSWORD ARE CORRECT OR NOT
    void validateLogin();

    // FOR REGISTRING NEW USER
    bool registerUser();

    // CHECKS WHETHER USER LODDEG IN OR NOT
    bool isLoginSuccessful() const;

    // CHECKS WHETHER THE USER IS REGISTERED OR NOT
    bool isRegistrationSuccessful() const;

    // RETURN THE LOGGEDIN USERNAME
    std::string getLoggedInUsername() const;

    // DESTRUCTOR
    ~LoginScreen();
};