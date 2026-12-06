#include "../include/LoginScreen.h"

LoginScreen::LoginScreen(const std::string &path,float width_arg,float height_arg):width{width_arg},height{height_arg},username{}, password{}, usernameActive{true}, passwordActive{false}, loginSuccessful{false}, registrationSuccessful{false}, isLoginMode{true}, background_texture{LoadTexture(path.c_str())},panelWidth{900},panelHeight{600},panelX{(int(width_arg)-panelWidth)/2},panelY{(int(height_arg)-panelHeight)/2},inputWidth{800},inputHeight{50},usernameInputX{panelX + (panelWidth-inputWidth)/2},usernameInputY{panelY + 170},passwordInputX{panelX + (panelWidth-inputWidth)/2},passwordInputY{usernameInputY + 110},buttonWidth{300},buttonHeight{65},buttonX{panelX+(panelWidth-buttonWidth)/2},buttonY{passwordInputY + 100},switchTextWidth{0},switchTextX{0},switchTextY{buttonY + buttonHeight + 20},message{},messageColor{WHITE}
{
    if (!IsTextureValid(background_texture))
    {
        TraceLog(LOG_ERROR, "Failed to load login screen texture: %s", path.c_str());
    }
}

void LoginScreen::draw() const
{
    // FOR BACKGROUND IMAGE
    DrawTexture(background_texture, 0, 0, WHITE);

    // FOR DARK RECTANGLE
    DrawRectangle(0,0,width,height,Fade(BLACK,0.5f));

    // FOR LOGIN PANEL
    DrawRectangleRounded(Rectangle{float(panelX),float(panelY),float(panelWidth),float(panelHeight)},0.2f,8,Fade(BLACK,0.8));

    // FOR TITLE
    int const textWidth = MeasureText("Zombie Survival Game",35);
    int const textX = panelX + (panelWidth-textWidth)/2;
    int const textY = panelY + 35;
    DrawText("Zombie Survival Game",textX,textY,40,WHITE);

    // FOR USERNAME INPUT BOX
    DrawRectangleRounded(Rectangle{float(usernameInputX),float(usernameInputY),float(inputWidth),float(inputHeight)},0.2f,8,LIGHTGRAY);

    // FOR BORDER WHEN ACTIVE
    if (usernameActive)
    {
        DrawRectangleRoundedLines(Rectangle{(float)usernameInputX, (float)usernameInputY,(float)inputWidth, (float)inputHeight},0.3f,5,BLUE);
    }

    // FOR USERNAME LABEL
    int const usernameLabelX = usernameInputX;
    int const usernameLabelY = usernameInputY - 35;
    DrawText("Username",usernameLabelX,usernameLabelY,25,WHITE);

    // FOR PASSWORD INPUT BOX
    DrawRectangleRounded(Rectangle{float(passwordInputX),float(passwordInputY),float(inputWidth),float(inputHeight)},0.2f,8,LIGHTGRAY);
    // FOR BORDER WHEN ACTIVE
    if (passwordActive)
    {
        DrawRectangleRoundedLines(Rectangle{(float)passwordInputX, (float)passwordInputY,(float)inputWidth, (float)inputHeight},0.3f,5,BLUE);
    }

    // FOR PASSWORD LABEL
    int const passwordLabelX = passwordInputX;
    int const passwordLabelY = passwordInputY - 35;
    DrawText("Password",passwordLabelX,passwordLabelY,25,WHITE);

    // FOR TEXT INSIDE USERNAME INPUT BOX
    DrawText(username.c_str(),usernameInputX + 15,usernameInputY + 15,20,BLACK);
    // FOR CURSOR
    if (usernameActive)
    {
        int cursorX = usernameInputX + 15 + MeasureText(username.c_str(), 20);
        int cursorY = usernameInputY + 15;
        if (std::fmod(GetTime(), 1.0) < 0.5)
        {
            DrawLine(cursorX, cursorY, cursorX, cursorY + 25, BLACK);
        }
    }

    // FOR TEXT INSIDE PASSWORD INPUT BOX
    std::string maskedPassword = "";
    for (size_t i = 0; i < password.length(); i++)
    {
        maskedPassword += "*";
    }

    DrawText(maskedPassword.c_str(),passwordInputX + 15,passwordInputY + 15,20,BLACK);
    // FOR CURSOR
    if (passwordActive)
    {
        int cursorX = passwordInputX + 15 + MeasureText(maskedPassword.c_str(), 20);
        int cursorY = passwordInputY + 15;

        if (std::fmod(GetTime(), 1.0) < 0.5)
        {
            DrawLine(cursorX, cursorY, cursorX, cursorY + 25, BLACK);
        }
    }

    // GET MOUSE POSITION
    Vector2 mousePosition = GetMousePosition();

    // CHECK IF MOUSE IS OVER BUTTON
    bool mouseOverButton = CheckCollisionPointRec(mousePosition,Rectangle{(float)buttonX,(float)buttonY,(float)buttonWidth,(float)buttonHeight});

    // CHANGE BUTTON COLOR
    Color buttonColor = mouseOverButton? DARKBLUE : BLUE;
    
    // FOR DRAW BUTTON
    DrawRectangleRounded(Rectangle{(float)buttonX,(float)buttonY,(float)buttonWidth,(float)buttonHeight},0.3f,8,buttonColor);

    // FOR TEXT INSIDE BUTTON
    std::string buttonText = isLoginMode ? "LOGIN" : "REGISTER";
    int buttonTextWidth = MeasureText(buttonText.c_str(), 35);
    int buttonTextX = buttonX + (buttonWidth - buttonTextWidth) / 2;
    int buttonTextY = buttonY + (buttonHeight - 35) / 2;

    DrawText(buttonText.c_str(), buttonTextX, buttonTextY, 35, WHITE);

    // TEXT TO SWITCH BETWEEN LOGIN AND REGISTER
    std::string switchText = isLoginMode
        ? "Don't have an account? Register here"
        : "Already have an account? Login here";

    // CALCULATE TEXT WIDTH
    int switchTextWidth = MeasureText(switchText.c_str(), 20);

    // CENTER THE TEXT
    int switchTextX = panelX + (panelWidth - switchTextWidth) / 2;

    // DRAW THE TEXT
    DrawText(switchText.c_str(),switchTextX,switchTextY,20,WHITE);

    int messageWidth = MeasureText(message.c_str(), 20);
    int messageX = panelX + (panelWidth - messageWidth) / 2;

    DrawText(message.c_str(),messageX,switchTextY + 40,20,messageColor);

}

void LoginScreen::handleInput()
{
    Vector2 mousePosition = GetMousePosition();

    // FOR CHECKING WHETHER THE MOUSE IS INSIDE THE USERNAME INPUT BOX
    bool usernameClicked = CheckCollisionPointRec(mousePosition,Rectangle{float(usernameInputX),float(usernameInputY),float(inputWidth),float(inputHeight)});

    // FOR CHECKING WHETHER THE MOUSE IS INSIDE THE USERNAME INPUT BOX
    bool passwordClicked = CheckCollisionPointRec(mousePosition,Rectangle{float(passwordInputX),float(passwordInputY),float(inputWidth),float(inputHeight)});

    // FOR CHECKING WHETHER THE USERNAME OR PASSWORD INPUT BOX CLICKED OR NOT
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (usernameClicked)
        {
            usernameActive = true;
            passwordActive = false;
        }

        else if (passwordClicked)
        {
            passwordActive = true;
            usernameActive = false;
        }

        else
        {
            usernameActive = false;
            passwordActive = false;
        }
    }

    // FOR APPENDING/ENTERING THE CHARACTERS
    int key = 0;
    while ((key = GetCharPressed()) > 0)
    {
        if (usernameActive && username.length() < 20)
        {
            username += char(key);
        }

        else if (passwordActive && password.length() < 20)
        {
            password += char(key);
        }
    }

    // FOR HANDLIG THE BACKSPACE
    if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE))
    {
        if (usernameActive && username != "")
        {
            username.pop_back();
        }
        
        else if (passwordActive && password != "")
        {
            password.pop_back();
        }
        
    }

    // FOR CHANGING THE CURSOR
    if (usernameClicked || passwordClicked)
    {
        SetMouseCursor(MOUSE_CURSOR_IBEAM);
    }

    else
    {
        SetMouseCursor(MOUSE_CURSOR_DEFAULT);
    }

    // CHECK IF MOUSE IS OVER BUTTON
    bool mouseOverButton = CheckCollisionPointRec(mousePosition,Rectangle{(float)buttonX,(float)buttonY,(float)buttonWidth,(float)buttonHeight});

    // HANDLE BUTTON CLICK
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && mouseOverButton)
    {
        if (isLoginMode)
        {
            // validateLogin();
        }
        else
        {
            registerUser();
        }
    }

    // CALCULATE SWITCH TEXT DIMENSIONS
    std::string switchText = isLoginMode? "Don't have an account? Register here": "Already have an account? Login here";
    switchTextWidth = MeasureText(switchText.c_str(), 20);
    switchTextX = panelX + (panelWidth - switchTextWidth) / 2;

    // CHECK IF MOUSE IS OVER SWITCH TEXT
    bool mouseOverSwitchText = CheckCollisionPointRec(mousePosition,Rectangle{(float)switchTextX,(float)switchTextY,(float)switchTextWidth,25});

    // HANDLE SWITCH TEXT CLICK
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && mouseOverSwitchText)
    {
        isLoginMode = !isLoginMode;

        username.clear();
        password.clear();

        usernameActive = true;
        passwordActive = false;
    }
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && mouseOverButton)
    {
        if (isLoginMode)
        {
            validateLogin();
        }
        else
        {
            registerUser();
        }
    }
}


void LoginScreen::validateLogin()
{
    // CHECK EMPTY FIELDS
    if (username.empty() || password.empty())
    {
        message = "Please enter username and password!";
        messageColor = RED;
        return;
    }

    // OPEN FILE
    std::ifstream readFile("users.txt");

    if (!readFile.is_open())
    {
        message = "No registered users found!";
        messageColor = RED;
        return;
    }

    std::string storedUsername;
    std::string storedPassword;

    bool userFound = false;

    // SEARCH FOR MATCHING CREDENTIALS
    while (readFile >> storedUsername >> storedPassword)
    {
        if (storedUsername == username &&
            storedPassword == password)
        {
            userFound = true;
            break;
        }
    }

    readFile.close();

    // CHECK LOGIN RESULT
    if (userFound)
    {
        loginSuccessful = true;

        message = "Login successful!";
        messageColor = GREEN;
    }
    else
    {
        loginSuccessful = false;

        message = "Invalid username or password!";
        messageColor = RED;
    }
}


bool LoginScreen::registerUser()
{
    // CHECK EMPTY FIELDS
    if (username.empty() || password.empty())
    {
        message = "Username and password cannot be empty!";
        messageColor = RED;
        return false;
    }

    // OPEN FILE FOR READING
    std::ifstream readFile("users.txt");

    std::string storedUsername;
    std::string storedPassword;

    // CHECK IF USERNAME ALREADY EXISTS
    while (readFile >> storedUsername >> storedPassword)
    {
        if (storedUsername == username)
        {
            readFile.close();

            message = "Username already exists!";
            messageColor = RED;

            return false;
        }
    }

    readFile.close();

    // OPEN FILE FOR APPENDING
    std::ofstream writeFile("users.txt", std::ios::app);

    if (!writeFile.is_open())
    {
        message = "Unable to save account!";
        messageColor = RED;
        return false;
    }

    // SAVE USERNAME AND PASSWORD
    writeFile << username << " " << password << '\n';

    writeFile.close();

    message = "Registration successful!";
    messageColor = GREEN;

    username.clear();
    password.clear();

    isLoginMode = true;

    usernameActive = true;
    passwordActive = false;

    return true;
}

// DESTRUCTOR WILL UNLOAD THE LOGINSCREEN TEXTURE
LoginScreen::~LoginScreen()
{
    UnloadTexture(background_texture);
}


#include "raylib.h"
#include "../include/LoginScreen.h"

int main()
{
    const int screenWidth = 1672;
    const int screenHeight = 941;

    InitWindow(screenWidth, screenHeight, "Zombie Game - Login Test");
    SetTargetFPS(60);

    LoginScreen loginScreen{
        "assets/environment/map.png",
        (float)screenWidth,
        (float)screenHeight
    };

    while (!WindowShouldClose())
    {
        loginScreen.handleInput();

        BeginDrawing();
        ClearBackground(BLACK);

        loginScreen.draw();

        EndDrawing();
    }

    CloseWindow();

    return 0;
}