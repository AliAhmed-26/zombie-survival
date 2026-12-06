#include "../include/LoginScreen.h"

LoginScreen::LoginScreen(const std::string &path, float width_arg, float height_arg) : width{width_arg}, height{height_arg}, username{}, password{}, usernameActive{true}, passwordActive{false}, loginSuccessful{false}, registrationSuccessful{false}, isLoginMode{true}, background_texture{LoadTexture(path.c_str())}, panelWidth{650},
                                                                                       panelHeight{650},
                                                                                       panelX{(int(width_arg) - panelWidth) / 2},
                                                                                       panelY{(int(height_arg) - panelHeight) / 2},

                                                                                       inputWidth{480},
                                                                                       inputHeight{55},

                                                                                       usernameInputX{panelX + (panelWidth - inputWidth) / 2},
                                                                                       usernameInputY{panelY + 220},

                                                                                       passwordInputX{panelX + (panelWidth - inputWidth) / 2}, passwordInputY{usernameInputY + 115}, confirmPasswordInputX{panelX + (panelWidth - inputWidth) / 2}, confirmPasswordInputY{passwordInputY + 90}, buttonWidth{280},
                                                                                       buttonHeight{60}, buttonX{panelX + (panelWidth - buttonWidth) / 2}, buttonY{passwordInputY + 95}, switchTextWidth{0}, switchTextX{0}, switchTextY{buttonY + buttonHeight + 15}, message{}, messageColor{WHITE}
{
    if (!IsTextureValid(background_texture))
    {
        TraceLog(LOG_ERROR, "Failed to load login screen texture: %s", path.c_str());
    }
}
void LoginScreen::draw() const
{
    float screenWidth = (float)GetScreenWidth();
    float screenHeight = (float)GetScreenHeight();

    // BACKGROUND
    Rectangle source = {
        0, 0,
        (float)background_texture.width,
        (float)background_texture.height};

    Rectangle destination = {
        0, 0,
        screenWidth,
        screenHeight};

    DrawTexturePro(
        background_texture,
        source,
        destination,
        {0, 0},
        0.0f,
        WHITE);

    // DARK OVERLAY
    DrawRectangle(
        0, 0,
        (int)screenWidth,
        (int)screenHeight,
        Fade(BLACK, 0.65f));

    // LOGIN PANEL
    Rectangle panel = {
        (float)panelX,
        (float)panelY,
        (float)panelWidth,
        (float)panelHeight};

    DrawRectangleRounded(
        panel,
        0.08f,
        12,
        Fade(Color{15, 23, 42, 255}, 0.96f));

    DrawRectangleRoundedLinesEx(
        panel,
        0.08f,
        12,
        2.0f,
        Fade(SKYBLUE, 0.8f));

    // TITLE
    const char *title = "ZOMBIE SURVIVAL";

    DrawText(
        title,
        panelX + (panelWidth - MeasureText(title, 38)) / 2,
        panelY + 55,
        38,
        SKYBLUE);

    const char *subtitle = isLoginMode
                               ? "Welcome back! Login to continue"
                               : "Create your account";

    DrawText(
        subtitle,
        panelX + (panelWidth - MeasureText(subtitle, 18)) / 2,
        panelY + 115,
        18,
        LIGHTGRAY);

    // USERNAME LABEL
    DrawText(
        "USERNAME",
        usernameInputX,
        usernameInputY - 35,
        18,
        LIGHTGRAY);

    // USERNAME INPUT
    Rectangle usernameBox = {
        (float)usernameInputX,
        (float)usernameInputY,
        (float)inputWidth,
        (float)inputHeight};

    DrawRectangleRounded(
        usernameBox,
        0.18f,
        8,
        Color{30, 41, 59, 255});

    DrawRectangleRoundedLinesEx(
        usernameBox,
        0.18f,
        8,
        usernameActive ? 2.5f : 1.0f,
        usernameActive ? SKYBLUE : GRAY);

    DrawText(
        username.c_str(),
        usernameInputX + 18,
        usernameInputY + 17,
        20,
        WHITE);

    // USERNAME CURSOR
    if (usernameActive && std::fmod(GetTime(), 1.0) < 0.5)
    {
        int cursorX = usernameInputX + 18 +
                      MeasureText(username.c_str(), 20);

        DrawLine(
            cursorX,
            usernameInputY + 15,
            cursorX,
            usernameInputY + 40,
            SKYBLUE);
    }

    // PASSWORD LABEL
    DrawText(
        "PASSWORD",
        passwordInputX,
        passwordInputY - 35,
        18,
        LIGHTGRAY);

    // PASSWORD INPUT
    Rectangle passwordBox = {
        (float)passwordInputX,
        (float)passwordInputY,
        (float)inputWidth,
        (float)inputHeight};

    DrawRectangleRounded(
        passwordBox,
        0.18f,
        8,
        Color{30, 41, 59, 255});

    DrawRectangleRoundedLinesEx(
        passwordBox,
        0.18f,
        8,
        passwordActive ? 2.5f : 1.0f,
        passwordActive ? SKYBLUE : GRAY);

    // MASKED PASSWORD
    std::string maskedPassword(password.length(), '*');

    DrawText(
        maskedPassword.c_str(),
        passwordInputX + 18,
        passwordInputY + 17,
        20,
        WHITE);

    // PASSWORD CURSOR
    if (passwordActive && std::fmod(GetTime(), 1.0) < 0.5)
    {
        int cursorX = passwordInputX + 18 +
                      MeasureText(maskedPassword.c_str(), 20);

        DrawLine(
            cursorX,
            passwordInputY + 15,
            cursorX,
            passwordInputY + 40,
            SKYBLUE);
    }

    // CONFIRM PASSWORD FIELD (REGISTER MODE ONLY)
    if (!isLoginMode)
    {
        DrawText(
            "CONFIRM PASSWORD",
            confirmPasswordInputX,
            confirmPasswordInputY - 25,
            18,
            LIGHTGRAY);

        Rectangle confirmPasswordBox = {
            (float)confirmPasswordInputX,
            (float)confirmPasswordInputY,
            (float)inputWidth,
            (float)inputHeight};

        DrawRectangleRounded(
            confirmPasswordBox,
            0.18f,
            8,
            Color{30, 41, 59, 255});

        DrawRectangleRoundedLinesEx(
            confirmPasswordBox,
            0.18f,
            8,
            confirmPasswordActive ? 2.5f : 1.0f,
            confirmPasswordActive ? SKYBLUE : GRAY);

        std::string maskedConfirmPassword(
            confirmPassword.length(), '*');

        DrawText(
            maskedConfirmPassword.c_str(),
            confirmPasswordInputX + 18,
            confirmPasswordInputY + 17,
            20,
            WHITE);

        if (confirmPasswordActive && std::fmod(GetTime(), 1.0) < 0.5)
        {
            int cursorX = confirmPasswordInputX + 18 +
                          MeasureText(maskedConfirmPassword.c_str(), 20);

            DrawLine(
                cursorX,
                confirmPasswordInputY + 15,
                cursorX,
                confirmPasswordInputY + 40,
                SKYBLUE);
        }
    }
    // LOGIN / REGISTER BUTTON
    Vector2 mousePosition = GetMousePosition();

    Rectangle button = {
        (float)buttonX,
        (float)buttonY,
        (float)buttonWidth,
        (float)buttonHeight};

    bool mouseOverButton =
        CheckCollisionPointRec(mousePosition, button);

    Color buttonColor = mouseOverButton
                            ? Color{0, 140, 220, 255}
                            : Color{0, 100, 180, 255};

    DrawRectangleRounded(
        button,
        0.2f,
        10,
        buttonColor);

    DrawRectangleRoundedLinesEx(
        button,
        0.2f,
        10,
        1.5f,
        SKYBLUE);

    const char *buttonText = isLoginMode
                                 ? "LOGIN"
                                 : "REGISTER";

    DrawText(
        buttonText,
        buttonX + (buttonWidth - MeasureText(buttonText, 25)) / 2,
        buttonY + 17,
        25,
        WHITE);

    // SWITCH LOGIN / REGISTER
    std::string switchText = isLoginMode
                                 ? "Don't have an account? Register here"
                                 : "Already have an account? Login here";

    int switchWidth = MeasureText(switchText.c_str(), 18);

    int switchX = panelX + (panelWidth - switchWidth) / 2;

    DrawText(
        switchText.c_str(),
        switchX,
        switchTextY,
        18,
        SKYBLUE);

    // MESSAGE
    int messageWidth = MeasureText(message.c_str(), 18);

    DrawText(
        message.c_str(),
        panelX + (panelWidth - messageWidth) / 2,
        switchTextY + 40,
        18,
        messageColor);
}
void LoginScreen::handleInput()
{
    Vector2 mousePosition = GetMousePosition();

    Rectangle usernameBox = {
        (float)usernameInputX,
        (float)usernameInputY,
        (float)inputWidth,
        (float)inputHeight};

    Rectangle passwordBox = {
        (float)passwordInputX,
        (float)passwordInputY,
        (float)inputWidth,
        (float)inputHeight};

    Rectangle confirmPasswordBox = {
        (float)confirmPasswordInputX,
        (float)confirmPasswordInputY,
        (float)inputWidth,
        (float)inputHeight};

    bool usernameClicked =
        CheckCollisionPointRec(mousePosition, usernameBox);

    bool passwordClicked =
        CheckCollisionPointRec(mousePosition, passwordBox);

    bool confirmPasswordClicked =
        !isLoginMode &&
        CheckCollisionPointRec(mousePosition, confirmPasswordBox);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        usernameActive = usernameClicked;
        passwordActive = passwordClicked;
        confirmPasswordActive = confirmPasswordClicked;
    }

    // Character input
    int key = 0;

    while ((key = GetCharPressed()) > 0)
    {
        if (usernameActive && username.length() < 20)
        {
            username += (char)key;
        }
        else if (passwordActive && password.length() < 20)
        {
            password += (char)key;
        }
        else if (confirmPasswordActive &&
                 confirmPassword.length() < 20)
        {
            confirmPassword += (char)key;
        }
    }

    // Backspace
    if (IsKeyPressed(KEY_BACKSPACE) ||
        IsKeyPressedRepeat(KEY_BACKSPACE))
    {
        if (usernameActive && !username.empty())
        {
            username.pop_back();
        }
        else if (passwordActive && !password.empty())
        {
            password.pop_back();
        }
        else if (confirmPasswordActive &&
                 !confirmPassword.empty())
        {
            confirmPassword.pop_back();
        }
    }

    // Cursor
    if (usernameClicked || passwordClicked ||
        confirmPasswordClicked)
    {
        SetMouseCursor(MOUSE_CURSOR_IBEAM);
    }
    else
    {
        SetMouseCursor(MOUSE_CURSOR_DEFAULT);
    }

    // Dynamic button position
    buttonY = isLoginMode
                  ? passwordInputY + 95
                  : confirmPasswordInputY + 85;

    switchTextY = buttonY + buttonHeight + 15;

    Rectangle button = {
        (float)buttonX,
        (float)buttonY,
        (float)buttonWidth,
        (float)buttonHeight};

    bool mouseOverButton =
        CheckCollisionPointRec(mousePosition, button);

    // Switch text dimensions
    std::string switchText = isLoginMode
                                 ? "Don't have an account? Register here"
                                 : "Already have an account? Login here";

    switchTextWidth = MeasureText(switchText.c_str(), 18);
    switchTextX = panelX + (panelWidth - switchTextWidth) / 2;

    Rectangle switchBox = {
        (float)switchTextX,
        (float)switchTextY,
        (float)switchTextWidth,
        25};

    bool mouseOverSwitchText =
        CheckCollisionPointRec(mousePosition, switchBox);

    // Switch Login / Register
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        mouseOverSwitchText)
    {
        isLoginMode = !isLoginMode;

        username.clear();
        password.clear();
        confirmPassword.clear();

        usernameActive = true;
        passwordActive = false;
        confirmPasswordActive = false;

        message.clear();
    }

    // Login / Register button
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        mouseOverButton)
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
    if (username.empty() || password.empty() ||
        confirmPassword.empty())
    {
        message = "Please fill all fields!";
        messageColor = RED;
        return false;
    }

    // CHECK PASSWORD MATCH
    if (password != confirmPassword)
    {
        message = "Passwords do not match!";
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
    confirmPassword.clear();
    confirmPasswordActive = false;

    return true;
}

// DESTRUCTOR WILL UNLOAD THE LOGINSCREEN TEXTURE
LoginScreen::~LoginScreen()
{
    UnloadTexture(background_texture);
}

bool LoginScreen::isLoginSuccessful() const
{
    return loginSuccessful;
}

std::string LoginScreen::getLoggedInUsername() const
{
    return username;
}
