#include <stdio.h>
#include <math.h>
#include "helpers.h"

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            RGBTRIPLE px = image[i][j];
            int avg_clr = round((float)(px.rgbtRed + px.rgbtGreen + px.rgbtBlue) / 3);

            image[i][j].rgbtRed = avg_clr;
            image[i][j].rgbtGreen = avg_clr;
            image[i][j].rgbtBlue = avg_clr;
        }
    }
    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            RGBTRIPLE px = image[i][j];
            int sepia_red = round(.393 * px.rgbtRed + .769 * px.rgbtGreen + .189 * px.rgbtBlue);
            int sepia_green = round(.349 * px.rgbtRed + .686 * px.rgbtGreen + .168 * px.rgbtBlue);
            int sepia_blue = round(.272 * px.rgbtRed + .534 * px.rgbtGreen + .131 * px.rgbtBlue);
            int sepia_clrs[] = {sepia_red, sepia_green, sepia_blue};
            for (int k = 0; k < 3; k++)
            {
                if (sepia_clrs[k] > 255) sepia_clrs[k] = 255;
            }

            image[i][j].rgbtRed = sepia_clrs[0];
            image[i][j].rgbtGreen = sepia_clrs[1];
            image[i][j].rgbtBlue = sepia_clrs[2];
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0, w_half = width / 2; j < w_half; j++)
        {
            RGBTRIPLE px = image[i][j];

            image[i][j].rgbtRed = image[i][width - 1 - j].rgbtRed;
            image[i][j].rgbtGreen = image[i][width - 1 - j].rgbtGreen;
            image[i][j].rgbtBlue = image[i][width - 1 - j].rgbtBlue;

            image[i][width - 1 - j].rgbtRed = px.rgbtRed;
            image[i][width - 1 - j].rgbtGreen = px.rgbtGreen;
            image[i][width - 1 - j].rgbtBlue = px.rgbtBlue;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];
    // Create copy
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Look for surrounding pixels
            RGBTRIPLE surr_clrs[9];
            int surr_num = 0;
            int rows[] = {i - 1, i, i + 1};
            int cells[] = {j - 1, j, j + 1};

            for (int k = 0; k < 3; k++)
            {
                if (rows[k] >= 0 && rows[k] <= height - 1)
                {
                    for (int l = 0; l < 3; l++)
                    {
                        if (cells[l] >= 0 && cells[l] <= width - 1)
                        {
                            surr_clrs[surr_num] = image[rows[k]][cells[l]];
                            surr_num++;
                        }
                    }
                }
            }

            // Calculate and assign average
            float red_sum = 0;
            float green_sum = 0;
            float blue_sum = 0;

            for (int k = 0; k < surr_num; k++)
            {
                red_sum += surr_clrs[k].rgbtRed;
                green_sum += surr_clrs[k].rgbtGreen;
                blue_sum += surr_clrs[k].rgbtBlue;
            }

            RGBTRIPLE blurred_px;
            blurred_px.rgbtRed = round(red_sum / surr_num);
            blurred_px.rgbtGreen = round(green_sum / surr_num);
            blurred_px.rgbtBlue = round(blue_sum / surr_num);

            copy[i][j] = blurred_px;
        }
    }

    // Parse copy to original image
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = copy[i][j];
        }
    }
    return;
}
