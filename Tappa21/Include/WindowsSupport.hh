#ifdef _WIN32
    #define WIN32_LEAN_AND_MEAN
    #ifndef NOMINMAX
        #define NOMINMAX //Senza questo windows.h rompe std::min / std::max
    #endif
    #include <windows.h>
    #include <dwmapi.h>
    #include <algorithm>
#endif

#include <SFML/Graphics/RenderWindow.hpp>

void FitWindowToWorkArea(sf::RenderWindow& window) {
#ifdef _WIN32
    HWND handle = static_cast<HWND>(window.getNativeHandle());
    if (!handle) return;

    RECT workArea{};
    if (!SystemParametersInfo(SPI_GETWORKAREA, 0, &workArea, 0)) return;

    RECT outer{};
    if (!GetWindowRect(handle, &outer)) return;

    // Differenza tra rettangolo esterno (con bordo/ombra DWM) e bounds visibili
    RECT dwmBounds{};
    int dwmLeft = 0, dwmTop = 0, dwmRight = 0, dwmBottom = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(handle, DWMWA_EXTENDED_FRAME_BOUNDS, &dwmBounds, sizeof(dwmBounds)))) {
        dwmLeft   = std::max(0L, dwmBounds.left - outer.left);
        dwmTop    = std::max(0L, dwmBounds.top - outer.top);
        dwmRight  = std::max(0L, outer.right - dwmBounds.right);
        dwmBottom = std::max(0L, outer.bottom - dwmBounds.bottom);
    }

    int workWidth  = workArea.right - workArea.left;
    int workHeight = workArea.bottom - workArea.top;

    // Posizione e dimensione passate a SetWindowPos per allineare il bordo visibile alla workArea
    int posX = workArea.left - dwmLeft;
    int posY = workArea.top - dwmTop;
    int outerWidth  = workWidth + dwmLeft + dwmRight;
    int outerHeight = workHeight + dwmTop + dwmBottom;

    SetWindowPos(
        handle,
        nullptr,
        posX,
        posY,
        outerWidth,
        outerHeight,
        SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_NOACTIVATE
    );
#else
    (void)window;
#endif
}