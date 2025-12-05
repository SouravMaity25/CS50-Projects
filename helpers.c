// Applies filters to an image

#include "helpers.h"
#include <math.h>
#include <stdio.h>

// Can hold long RGB values
typedef struct
{
    LONG rgbtBlue;
    LONG rgbtGreen;
    LONG rgbtRed;
} RGBLONGTRIPLE;

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    // Iterte through pixels
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Get the average colour of the pixel's RGB values
            int avgColor = round((image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue) / 3.0);

            // Set pixel's RGB values to their average
            image[i][j].rgbtRed = avgColor;
            image[i][j].rgbtGreen = avgColor;
            image[i][j].rgbtBlue = avgColor;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    // Iterate over each pixel
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            RGBTRIPLE buffer;

            // Put pixel's RGB values into buffer
            buffer.rgbtRed = image[i][j].rgbtRed;
            buffer.rgbtGreen = image[i][j].rgbtGreen;
            buffer.rgbtBlue = image[i][j].rgbtBlue;

            // Mirror left pixel's RGB values to right
            image[i][j].rgbtRed = image[i][width - 1 - j].rgbtRed;
            image[i][j].rgbtGreen = image[i][width - 1 - j].rgbtGreen;
            image[i][j].rgbtBlue = image[i][width - 1 - j].rgbtBlue;

            // Put buffer (right pixel's) RGB values to left pixels
            image[i][width - 1 - j].rgbtRed = buffer.rgbtRed;
            image[i][width - 1 - j].rgbtGreen = buffer.rgbtGreen;
            image[i][width - 1 - j].rgbtBlue = buffer.rgbtBlue;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBLONGTRIPLE newImage[height][width];

    // Iterate over each pixel
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int pixNum = 0;

            // Zero new image pixel's RGB values
            newImage[i][j].rgbtRed = 0;
            newImage[i][j].rgbtGreen = 0;
            newImage[i][j].rgbtBlue = 0;

            // Iterate over 3x3 grid around pixel
            for (int k = 0; k < 3; k++)
            {
                for (int l = 0; l < 3; l++)
                {
                    // If pixel not out of bounds add ts value to RGB value sum
                    if (((i - 1 + k) >= 0 && (i - 1 + k) < height) && ((j - 1 + l) >= 0 && (j - 1 + l) < width))
                    {
                        newImage[i][j].rgbtRed += image[i - 1 + k][j - 1 + l].rgbtRed;
                        newImage[i][j].rgbtGreen += image[i - 1 + k][j - 1 + l].rgbtGreen;
                        newImage[i][j].rgbtBlue += image[i - 1 + k][j - 1 + l].rgbtBlue;
                        pixNum++;
                    }
                }
            }

            // Divide RGB value sum by number of pixels
            newImage[i][j].rgbtRed = round(newImage[i][j].rgbtRed / (float) pixNum);
            newImage[i][j].rgbtGreen = round(newImage[i][j].rgbtGreen / (float) pixNum);
            newImage[i][j].rgbtBlue = round(newImage[i][j].rgbtBlue / (float) pixNum);
        }
    }

    // Iterate over new image pixels
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Cap RGB values at 255
            if (newImage[i][j].rgbtRed > 255)
            {
                newImage[i][j].rgbtRed = 255;
            }
            if (newImage[i][j].rgbtGreen > 255)
            {
                newImage[i][j].rgbtGreen = 255;
            }
            if (newImage[i][j].rgbtBlue > 255)
            {
                newImage[i][j].rgbtBlue = 255;
            }

            // Assign new image pixel to corresponding old image pixel
            image[i][j].rgbtRed = newImage[i][j].rgbtRed;
            image[i][j].rgbtGreen = newImage[i][j].rgbtGreen;
            image[i][j].rgbtBlue = newImage[i][j].rgbtBlue;
        }
    }
    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    RGBLONGTRIPLE newImage[height][width];
    RGBLONGTRIPLE Gx;
    RGBLONGTRIPLE Gy;

    // Assign Gx and Gy kernel values
    int GxKernel[9] = {-1, 0, 1, -2, 0, 2, -1, 0, 1};
    int GyKernel[9] = {-1, -2, -1,0 , 0, 0, 1, 2, 1};

    // Iterate over each pixel
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Zero new image pixel's RGB values
            int pixNum = 0;
            newImage[i][j].rgbtRed = 0;
            newImage[i][j].rgbtGreen = 0;
            newImage[i][j].rgbtBlue = 0;

            // Zero Gx values
            Gx.rgbtRed = 0;
            Gx.rgbtGreen = 0;
            Gx.rgbtBlue = 0;

            // Zero Gy values
            Gy.rgbtRed = 0;
            Gy.rgbtGreen = 0;
            Gy.rgbtBlue = 0;

            // Iterate over 3x3 grid around pixel
            for (int k = 0; k < 3; k++)
            {
                for (int l = 0; l < 3; l++)
                {
                    if (((i - 1 + k) >= 0 && (i - 1 + k) < height) && ((j - 1 + l) >= 0 && (j - 1 + l) < width))
                    {
                        // Add pixel's RGB values times corresponding Gx kernel value to Gx
                        Gx.rgbtRed += image[i - 1 + k][j - 1 + l].rgbtRed * GxKernel[pixNum];
                        Gx.rgbtGreen += image[i - 1 + k][j - 1 + l].rgbtGreen * GxKernel[pixNum];
                        Gx.rgbtBlue += image[i - 1 + k][j - 1 + l].rgbtBlue * GxKernel[pixNum];

                        // Add pixel's RGB values times corresponding Gy kernel value to Gy
                        Gy.rgbtRed += image[i - 1 + k][j - 1 + l].rgbtRed * GyKernel[pixNum];
                        Gy.rgbtGreen += image[i - 1 + k][j - 1 + l].rgbtGreen * GyKernel[pixNum];
                        Gy.rgbtBlue += image[i - 1 + k][j - 1 + l].rgbtBlue * GyKernel[pixNum];
                    }
                    pixNum++;
                }
            }

            // Merge new image's RGB Gx and Gy values
            newImage[i][j].rgbtRed = round(sqrt(pow(Gx.rgbtRed, 2) + pow(Gy.rgbtRed, 2)));
            newImage[i][j].rgbtGreen = round(sqrt(pow(Gx.rgbtGreen, 2) + pow(Gy.rgbtGreen, 2)));
            newImage[i][j].rgbtBlue = round(sqrt(pow(Gx.rgbtBlue, 2) + pow(Gy.rgbtBlue, 2)));
        }
    }

    // Iterate over new image pixels
    for (int i = 0; i < height; i++)
    {
        // Cap RGB values at 255
        for (int j = 0; j < width; j++)
        {
            if (newImage[i][j].rgbtRed > 255)
            {
                newImage[i][j].rgbtRed = 255;
            }
            if (newImage[i][j].rgbtGreen > 255)
            {
                newImage[i][j].rgbtGreen = 255;
            }
            if (newImage[i][j].rgbtBlue > 255)
            {
                newImage[i][j].rgbtBlue = 255;
            }

            // Assign new image pixel to corresponding old image pixel
            image[i][j].rgbtRed = newImage[i][j].rgbtRed;
            image[i][j].rgbtGreen = newImage[i][j].rgbtGreen;
            image[i][j].rgbtBlue = newImage[i][j].rgbtBlue;
        }
    }
    return;
}
