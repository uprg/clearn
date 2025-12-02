// /**
//  * cl /TC /O2 /Wall /Zi /DEBUG /fsanitize=address,undefined windows\screenshot.c /link gdi32.lib user32.lib
//  */

#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>

int SaveBitmapToFile(HBITMAP hBitmap, HDC hDC, const char *filename) {
    BITMAP bmp;
    GetObject(hBitmap, sizeof(BITMAP), &bmp);

    BITMAPFILEHEADER bmfHeader;
    BITMAPINFOHEADER bi;

    bi.biSize = sizeof(BITMAPINFOHEADER);
    bi.biWidth = bmp.bmWidth;
    bi.biHeight = bmp.bmHeight;
    bi.biPlanes = 1;
    bi.biBitCount = 24;
    bi.biCompression = BI_RGB;
    bi.biSizeImage = 0;
    bi.biXPelsPerMeter = 0;
    bi.biYPelsPerMeter = 0;
    bi.biClrUsed = 0;
    bi.biClrImportant = 0;

    DWORD bmpSize = ((bmp.bmWidth * 24 + 31) / 32) * 4 * bmp.bmHeight;

    char *bmpData = (char *)malloc(bmpSize);
    if (!bmpData) return 0;

    GetDIBits(hDC, hBitmap, 0, bmp.bmHeight, bmpData, (BITMAPINFO *)&bi, DIB_RGB_COLORS);

    FILE *file = fopen(filename, "wb");
    if (!file) return 0;

    bmfHeader.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
    bmfHeader.bfSize = bmfHeader.bfOffBits + bmpSize;
    bmfHeader.bfType = 0x4D42;

    fwrite(&bmfHeader, sizeof(bmfHeader), 1, file);
    fwrite(&bi, sizeof(bi), 1, file);
    fwrite(bmpData, bmpSize, 1, file);

    fclose(file);
    free(bmpData);

    return 1;
}

int main() {
    int width  = GetSystemMetrics(SM_CXSCREEN);
    int height = GetSystemMetrics(SM_CYSCREEN);

    HDC hScreenDC = GetDC(NULL);
    HDC hMemDC = CreateCompatibleDC(hScreenDC);

    HBITMAP hBitmap = CreateCompatibleBitmap(hScreenDC, width, height);
    SelectObject(hMemDC, hBitmap);

    BitBlt(hMemDC, 0, 0, width, height, hScreenDC, 0, 0, SRCCOPY);

    SaveBitmapToFile(hBitmap, hScreenDC, "screenshot.bmp");

    DeleteObject(hBitmap);
    DeleteDC(hMemDC);
    ReleaseDC(NULL, hScreenDC);

    return 0;
}
