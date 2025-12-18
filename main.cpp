#include "DitheringApp.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSizePolicy>
#include <QFileDialog>
#include <QPixmap>
#include <QImage>
#include <QColor>
#include <QMessageBox>
#include <QRandomGenerator>
#include <QPainter>
#include <QtMath>

DitheringApp::DitheringApp(int argc, char *argv[]) : QApplication(argc, argv)
{
    setupUI();
}

DitheringApp::~DitheringApp()
{
    // Qt handles child widget memory management automatically via the object tree.
}

void DitheringApp::setupUI()
{
    // --- Main Container Setup ---
    mainWidget = new QWidget;
    mainWidget->setWindowTitle("Image Dithering Studio"); // Added window title
    mainWidget->setStyleSheet("background-color: #f0f0f0;");
    QVBoxLayout *mainLayout = new QVBoxLayout(mainWidget);

    // --- Image Display Area ---
    QWidget *imageLabelWidget = new QWidget;
    imageLabelWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    mainLayout->addWidget(imageLabelWidget);

    imageLabel.setAlignment(Qt::AlignCenter);
    imageLabel.setScaledContents(true); // Allows image to resize with window
    
    // Add label to layout
    QVBoxLayout *imageLayout = new QVBoxLayout(imageLabelWidget);
    imageLayout->addWidget(&imageLabel);

    // --- Control Buttons Area ---
    QHBoxLayout *buttonLayout = new QHBoxLayout;

    // Import Button
    importImageButton.setText("Import Image");
    importImageButton.setMinimumWidth(120);
    importImageButton.setStyleSheet("background-color: #4CAF50; color: white; border-radius: 4px; padding: 6px;");
    connect(&importImageButton, SIGNAL(clicked()), this, SLOT(importImage()));

    // Effects Menu Button
    effectButton.setText("Effects");
    effectButton.setMinimumWidth(120);
    effectButton.setStyleSheet("background-color: #008CBA; color: white; border-radius: 4px; padding: 6px;");
    connect(&effectButton, SIGNAL(clicked()), this, SLOT(showContextMenu()));

    // Options Menu Button
    optionButton.setText("Options");
    optionButton.setMinimumWidth(120);
    optionButton.setStyleSheet("background-color: #f44336; color: white; border-radius: 4px; padding: 6px;");
    connect(&optionButton, SIGNAL(clicked()), this, SLOT(showOptionMenu()));

    buttonLayout->addWidget(&importImageButton);
    buttonLayout->addWidget(&effectButton);
    buttonLayout->addWidget(&optionButton);

    mainLayout->addStretch(); // Push buttons to the bottom
    mainLayout->addLayout(buttonLayout);

    // Initial window size
    mainWidget->resize(1000, 800);
    mainWidget->show();
}

void DitheringApp::importImage()
{
    QString filePath = QFileDialog::getOpenFileName(nullptr, "Select an Image", "", "Images (*.png *.jpg *.bmp)");

    if (!filePath.isEmpty())
    {
        originalImage = QImage(filePath);
        
        // Ensure image format is valid for pixel manipulation
        if(originalImage.format() != QImage::Format_RGB32 && originalImage.format() != QImage::Format_ARGB32) {
            originalImage = originalImage.convertToFormat(QImage::Format_ARGB32);
        }

        currentImage = originalImage;

        // Calculate aspect-ratio correct dimensions
        int desiredHeight = DESIRED_HEIGHT;
        int desiredWidth = static_cast<int>((originalImage.width() * desiredHeight) / static_cast<double>(originalImage.height()));

        // Display the image
        imageLabel.setPixmap(QPixmap::fromImage(currentImage.scaledToHeight(desiredHeight, Qt::SmoothTransformation)));

        // Adjust window size to fit image
        mainWidget->resize(qMax(desiredWidth, 600), desiredHeight + 100);
    }
}

void DitheringApp::showContextMenu()
{
    QMenu contextMenu;
    
    contextMenu.addAction("Apply GrayScale", this, SLOT(applyGrayscaleEffect()));
    contextMenu.addAction("Apply Random Dither", this, SLOT(applyRandomDithering()));
    contextMenu.addAction("Apply Ordered Dither", this, SLOT(applyOrderedDither()));
    contextMenu.addAction("Apply Clustered-Dot Dither", this, SLOT(applyClusteredDotDither()));
    contextMenu.addAction("Apply Error Diffusion (Floyd-Steinberg)", this, SLOT(applyErrorDiffusion()));

    contextMenu.exec(QCursor::pos());
}

void DitheringApp::showOptionMenu()
{
    QMenu contextMenu2;

    contextMenu2.addAction("Restore Original", this, SLOT(restoreOriginalImage()));
    contextMenu2.addAction("Enhance Edges", this, SLOT(enhanceEdges()));
    contextMenu2.addAction("Save Image", this, SLOT(saveImage()));
    contextMenu2.addAction("Clear / Delete", this, SLOT(discardImage()));

    contextMenu2.exec(QCursor::pos());
}

QImage DitheringApp::toGrayscale(const QImage &image)
{
    QImage grayscaleImage = image;
    for (int y = 0; y < grayscaleImage.height(); ++y)
    {
        for (int x = 0; x < grayscaleImage.width(); ++x)
        {
            QColor color = grayscaleImage.pixelColor(x, y);
            // Standard luminosity formula: 0.299R + 0.587G + 0.114B
            int grayValue = qGray(color.rgb()); 
            grayscaleImage.setPixelColor(x, y, QColor(grayValue, grayValue, grayValue));
        }
    }
    return grayscaleImage;
}

void DitheringApp::applyGrayscaleEffect()
{
    if (imageLabel.pixmap().isNull()) return;

    QPixmap currentPixmap = imageLabel.pixmap().copy();
    currentImage = toGrayscale(currentPixmap.toImage());
    imageLabel.setPixmap(QPixmap::fromImage(currentImage));
}

void DitheringApp::applyRandomDithering()
{
    /**
     * Random Dithering:
     * Compares the pixel's normalized intensity (0.0 - 1.0) against a 
     * random threshold. If intensity > random, it's white; otherwise black.
     * This adds noise but breaks up banding.
     */
    
    if (imageLabel.pixmap().isNull()) return;

    currentImage = imageLabel.pixmap().toImage();

    for (int y = 0; y < currentImage.height(); ++y)
    {
        for (int x = 0; x < currentImage.width(); ++x)
        {
            QColor color = currentImage.pixelColor(x, y);
            
            // Calculate luminosity
            int grayValue = qGray(color.rgb());
            double intensity = static_cast<double>(grayValue) / 255.0;

            // Apply threshold
            if (QRandomGenerator::global()->generateDouble() < intensity)
            {
                currentImage.setPixelColor(x, y, Qt::white);
            }
            else
            {
                currentImage.setPixelColor(x, y, Qt::black);
            }
        }
    }

    imageLabel.setPixmap(QPixmap::fromImage(currentImage));
}

void DitheringApp::applyOrderedDither()
{
    /**
     * Ordered Dithering (Bayer Matrix):
     * Uses a fixed 4x4 threshold matrix. This creates a crosshatch pattern
     * that preserves detail better than random dithering without error diffusion calculation costs.
     */

    if (imageLabel.pixmap().isNull()) return;

    currentImage = imageLabel.pixmap().toImage();
    int matrixSize = 4;

    // Bayer Matrix 4x4
    int orderedDitherMatrix[4][4] = {
            {1, 9, 3, 11},
            {13, 5, 15, 7},
            {4, 12, 2, 10},
            {16, 8, 14, 6}
    };

    for (int y = 0; y < currentImage.height(); ++y)
    {
        for (int x = 0; x < currentImage.width(); ++x)
        {
            QColor color = currentImage.pixelColor(x, y);
            int grayValue = qGray(color.rgb());

            // Map coordinates to matrix
            int i = x % matrixSize;
            int j = y % matrixSize;
            
            // Normalize intensity
            double intensity = static_cast<double>(grayValue) / 255.0;
            
            // Check against Bayer threshold
            if (orderedDitherMatrix[i][j] + 0.5 < (1 - intensity) * matrixSize * matrixSize)
            {
                currentImage.setPixelColor(x, y, Qt::black);
            }
            else
            {
                currentImage.setPixelColor(x, y, Qt::white);
            }
        }
    }

    imageLabel.setPixmap(QPixmap::fromImage(currentImage));
}

void DitheringApp::applyClusteredDotDither()
{
    /**
     * Clustered-Dot Dither:
     * Similar to halftone printing used in newspapers. 
     * Uses a smaller matrix to group dots together.
     */

    if (imageLabel.pixmap().isNull()) return;

    currentImage = imageLabel.pixmap().toImage();
    int clusteredMatrixSize = 2;

    int clusteredDotDitherMatrix[2][2] = {
            {0, 2},
            {3, 1}
    };

    for (int y = 0; y < currentImage.height(); ++y)
    {
        for (int x = 0; x < currentImage.width(); ++x)
        {
            QColor color = currentImage.pixelColor(x, y);
            double grayValue = qGray(color.rgb()) / 255.0;

            int threshold = clusteredDotDitherMatrix[x % clusteredMatrixSize][y % clusteredMatrixSize];

            if (grayValue >= threshold / static_cast<double>(clusteredMatrixSize * clusteredMatrixSize))
            {
                currentImage.setPixelColor(x, y, Qt::white);
            }
            else
            {
                currentImage.setPixelColor(x, y, Qt::black);
            }
        }
    }

    imageLabel.setPixmap(QPixmap::fromImage(currentImage));
}

void DitheringApp::applyErrorDiffusion() 
{
    /**
     * Floyd-Steinberg Error Diffusion:
     * Iterates pixels top-to-bottom, left-to-right.
     * When a pixel is quantized (forced to black or white), the "error" (difference)
     * is pushed to neighboring pixels that haven't been processed yet.
     */

    if (imageLabel.pixmap().isNull()) return;

    QImage sourceImage = imageLabel.pixmap().toImage();
    int height = sourceImage.height();
    int width = sourceImage.width();

    // Create a canvas with 1px padding to avoid boundary checks during diffusion
    QImage processingImage(width + 2, height + 2, QImage::Format_RGB32);
    processingImage.fill(Qt::black); 

    // Pre-populate with grayscale data
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int grayValue = qGray(sourceImage.pixel(x, y));
            processingImage.setPixelColor(x + 1, y + 1, QColor(grayValue, grayValue, grayValue));
        }
    }

    // Apply Diffusion
    for (int y = 1; y <= height; ++y) {
        for (int x = 1; x <= width; ++x) {
            int oldPixel = qGray(processingImage.pixel(x, y));
            
            // Quantize: Determine closest color (0 or 255)
            int newPixel = oldPixel > 127 ? 255 : 0;
            int quantizationError = oldPixel - newPixel;

            processingImage.setPixelColor(x, y, QColor(newPixel, newPixel, newPixel));

            // Distribute error to neighbors (Floyd-Steinberg coefficients)
            // Right (7/16), Bottom-Left (3/16), Bottom (5/16), Bottom-Right (1/16)
            
            auto distributeError = [&](int px, int py, int factor) {
                QColor c = processingImage.pixelColor(px, py);
                int newVal = qBound(0, c.red() + (quantizationError * factor / 16), 255);
                processingImage.setPixelColor(px, py, QColor(newVal, newVal, newVal));
            };

            distributeError(x + 1, y, 7);
            distributeError(x - 1, y + 1, 3);
            distributeError(x, y + 1, 5);
            distributeError(x + 1, y + 1, 1);
        }
    }

    // Crop padding and update display
    currentImage = processingImage.copy(1, 1, width, height);
    imageLabel.setPixmap(QPixmap::fromImage(currentImage.scaledToHeight(600, Qt::SmoothTransformation)));
}

void DitheringApp::restoreOriginalImage()
{
    if (originalImage.isNull()) return;

    int desiredHeight = DESIRED_HEIGHT;
    int desiredWidth = static_cast<int>((originalImage.width() * desiredHeight) / static_cast<double>(originalImage.height()));

    imageLabel.setPixmap(QPixmap::fromImage(originalImage.scaledToHeight(desiredHeight, Qt::SmoothTransformation)));
    currentImage = originalImage;
    mainWidget->resize(qMax(desiredWidth, 600), desiredHeight + 100);
}

void DitheringApp::enhanceEdges() {
    /**
     * Edge Enhancement (Convolution):
     * Applies a 3x3 kernel that exaggerates differences between adjacent pixels.
     * Kernel:
     * -1 -1 -1
     * -1  9 -1
     * -1 -1 -1
     */
     
    if (imageLabel.pixmap().isNull()) return;

    QPixmap currentPixmap = imageLabel.pixmap().copy();
    currentImage = toGrayscale(currentPixmap.toImage());
    QImage edgeEnhanced(currentImage.size(), currentImage.format());

    int kernelSize = 3;
    int edgeEnhanceKernel[9] = {
            -1, -1, -1,
            -1,  9, -1,
            -1, -1, -1
    };

    for (int y = 1; y < currentImage.height() - 1; ++y) {
        for (int x = 1; x < currentImage.width() - 1; ++x) {
            int sum = 0;
            
            // Apply Kernel
            for (int ky = 0; ky < kernelSize; ++ky) {
                for (int kx = 0; kx < kernelSize; ++kx) {
                    QColor color = currentImage.pixelColor(x + kx - 1, y + ky - 1);
                    sum += color.red() * edgeEnhanceKernel[ky * kernelSize + kx];
                }
            }

            int result = qBound(0, sum, 255);
            edgeEnhanced.setPixelColor(x, y, QColor(result, result, result));
        }
    }

    imageLabel.setPixmap(QPixmap::fromImage(edgeEnhanced));
}

void DitheringApp::saveImage()
{
    if (currentImage.isNull()) {
        QMessageBox::warning(mainWidget, "Save Error", "No image to save.");
        return;
    }

    QString saveFilePath = QFileDialog::getSaveFileName(nullptr, "Save Image", "", "Images (*.png *.jpg *.bmp)");
    if (!saveFilePath.isEmpty())
    {
        if (currentImage.save(saveFilePath)) {
            QMessageBox::information(mainWidget, "Success", "Image saved successfully!");
        } else {
            QMessageBox::critical(mainWidget, "Error", "Failed to save image.");
        }
    }
}

void DitheringApp::discardImage()
{
    imageLabel.clear();
    originalImage = QImage();
    currentImage = QImage();
    mainWidget->resize(600, 400);
}

int main(int argc, char *argv[])
{
    DitheringApp a(argc, argv);
    return a.exec();
}