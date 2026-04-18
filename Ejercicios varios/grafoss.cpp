#include <Windows.h> // Required for WinAPI functions
#include <vector>    // Required for std::vector
#include <commctrl.h> // Potentially useful for more advanced controls, but not strictly needed for this basic example.
                     // I'll keep it commented out for simplicity.

// Global vector to store all the points drawn on the screen
std::vector<POINT> puntos;

// Window Procedure: This function handles all messages sent to the window
LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    // Static variables to keep track of the previous point's coordinates
    // and if it's the very first point being drawn.
    static int xPrev = -1, yPrev = -1; // Coordinates of the previous point
    static bool primerPunto = true;    // Flag for the first click

    switch (msg) {
        case WM_LBUTTONDOWN: { // Message sent when the left mouse button is pressed
            // Get the x and y coordinates of the mouse click
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);

            // --- Drawing the point (red circle) ---
            HDC hdc = GetDC(hWnd); // Get a device context for drawing
            // Create a solid red brush to fill the circle
            HBRUSH hBrush = CreateSolidBrush(RGB(255, 0, 0));
            SelectObject(hdc, hBrush); // Select the brush into the device context
            // Draw an ellipse (a circle in this case) at the click position
            Ellipse(hdc, x - 5, y - 5, x + 5, y + 5);
            DeleteObject(hBrush); // Delete the brush after use to free resources
            ReleaseDC(hWnd, hdc); // Release the device context

            // --- Storing the new point ---
            POINT nuevoPunto;
            nuevoPunto.x = x;
            nuevoPunto.y = y;
            puntos.push_back(nuevoPunto); // Add the new point to our vector

            // --- Connecting with the previous point (blue line) ---
            if (!primerPunto) { // If it's not the very first point
                HDC hdcLine = GetDC(hWnd); // Get a device context for drawing the line
                // Create a solid blue pen with a thickness of 2
                HPEN hPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 255));
                SelectObject(hdcLine, hPen); // Select the pen into the device context
                MoveToEx(hdcLine, xPrev, yPrev, NULL); // Move to the previous point
                LineTo(hdcLine, x, y);                 // Draw a line to the current point
                DeleteObject(hPen); // Delete the pen after use
                ReleaseDC(hWnd, hdcLine); // Release the device context
            }

            // Update the previous point's coordinates to the current point
            xPrev = x;
            yPrev = y;
            primerPunto = false; // Now that we have at least one point, it's no longer the first point
            break;
        }

        case WM_RBUTTONDOWN: { // Message sent when the right mouse button is pressed
            if (!puntos.empty()) { // Check if there are any points to remove
                // Remove the last point from the vector
                puntos.pop_back();

                // Force the window to redraw. This is crucial because when you remove
                // a point, the old drawing is still there. InvalidateRect
                // marks the entire client area as needing to be repainted,
                // and UpdateWindow immediately sends a WM_PAINT message.
                InvalidateRect(hWnd, NULL, TRUE); // NULL for entire client area, TRUE to erase background
                UpdateWindow(hWnd);                // Force WM_PAINT message

                if (!puntos.empty()) { // If there are still points left after removal
                    // Set the previous point to the new last point in the vector
                    POINT ultimo = puntos.back();
                    xPrev = ultimo.x;
                    yPrev = ultimo.y;
                    primerPunto = false; // We still have points, so it's not the "first"
                } else {
                    // If all points are removed, reset the "first point" flag
                    primerPunto = true;
                    xPrev = -1; // Reset previous coordinates
                    yPrev = -1;
                }
            }
            break;
        }

        case WM_PAINT: { // Message sent when the window needs to be repainted
            PAINTSTRUCT ps;
            // BeginPaint prepares the window for painting and returns a device context
            HDC hdc = BeginPaint(hWnd, &ps);

            // --- Redraw all stored points ---
            for (size_t i = 0; i < puntos.size(); ++i) {
                int x = puntos[i].x;
                int y = puntos[i].y;
                
                HBRUSH hBrush = CreateSolidBrush(RGB(255, 0, 0)); // Red brush for points
                SelectObject(hdc, hBrush);
                Ellipse(hdc, x - 5, y - 5, x + 5, y + 5); // Draw the point
                DeleteObject(hBrush);
            }

            // --- Redraw lines between consecutive points ---
            if (puntos.size() > 1) { // Only draw lines if there are at least two points
                HPEN hPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 255)); // Blue pen for lines
                SelectObject(hdc, hPen);
                
                // Start drawing from the first point
                MoveToEx(hdc, puntos[0].x, puntos[0].y, NULL);
                
                // Draw lines to all subsequent points
                for (size_t i = 1; i < puntos.size(); ++i) {
                    LineTo(hdc, puntos[i].x, puntos[i].y);
                }
                DeleteObject(hPen);
            }
            
            // EndPaint releases the device context and validates the update region
            EndPaint(hWnd, &ps);
            break;
        }

        case WM_DESTROY: { // Message sent when the window is being closed
            PostQuitMessage(0); // Tell the message loop to exit
            break;
        }

        default: // For any other messages, let the default window procedure handle them
            return DefWindowProc(hWnd, msg, wParam, lParam);
    }
    return 0; // Indicate that the message was handled
}

// WinMain: The entry point of the Windows application
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASSEX wc;
    // Zero out the window class structure to ensure all members are initialized
    ZeroMemory(&wc, sizeof(WNDCLASSEX));

    // Fill in the window class structure
    wc.cbSize = sizeof(WNDCLASSEX);       // Size of the structure
    wc.style = CS_HREDRAW | CS_VREDRAW;   // Redraw if horizontal or vertical size changes
    wc.lpfnWndProc = WndProc;             // Pointer to our window procedure
    wc.hInstance = hInstance;             // Handle to the current instance
    wc.hCursor = LoadCursor(NULL, IDC_ARROW); // Default arrow cursor
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1); // Default window background color
    wc.lpszClassName = "DibujoApp";       // Class name for our window

    // Register the window class
    if (!RegisterClassEx(&wc)) {
        MessageBox(NULL, "Error al registrar la clase", "Error", MB_ICONERROR);
        return 1; // Exit if registration fails
    }

    // Create the main window
    HWND hWnd = CreateWindow(
        "DibujoApp",                    // Class name
        "Dibujar Puntos y Lineas",      // Window title
        WS_OVERLAPPEDWINDOW,            // Window style (standard window with title bar, etc.)
        CW_USEDEFAULT, CW_USEDEFAULT,   // Default position
        800, 600,                       // Window size (width, height)
        NULL, NULL,                     // Parent window (none), menu (none)
        hInstance,                      // Instance handle
        NULL                            // Additional parameters
    );

    if (!hWnd) {
        MessageBox(NULL, "Error al crear la ventana", "Error", MB_ICONERROR);
        return 1; // Exit if window creation fails
    }

    // Show and update the window
    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    // Message Loop: Processes messages sent to the window
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) { // Get messages until WM_QUIT is received
        TranslateMessage(&msg); // Translate virtual-key messages into character messages
        DispatchMessage(&msg);  // Dispatch the message to our WndProc
    }

    return (int)msg.wParam; // Return the exit code from WM_QUIT
}
