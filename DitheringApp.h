#ifndef DITHERINGAPP_H
#define DITHERINGAPP_H

/**
 * @file DitheringApp.h
 * @brief Main application class for the Image Dithering Tool.
 *
 * This class handles the UI setup, image loading, and the implementation
 * of various image processing algorithms including Grayscale, Random Dithering,
 * Ordered Dithering, Clustered-Dot Dithering, Error Diffusion, and Edge Enhancement.
 */

#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QGridLayout>
#include <QPushButton>
#include <QFileDialog>
#include <QImage>
#include <QPixmap>
#include <QCheckBox>
#include <QMenu>
#include <QAction>

class DitheringApp : public QApplication
{
    Q_OBJECT

public:
    DitheringApp(int argc, char **argv);
    ~DitheringApp();

private slots:
    // --- UI Interactions ---
    void importImage();
    void showContextMenu();
    void showOptionMenu();

    // --- Image Processing Algorithms ---
    void applyGrayscaleEffect();
    void applyRandomDithering();
    void applyClusteredDotDither();
    void applyOrderedDither();
    void applyErrorDiffusion(); // Implements Floyd-Steinberg algorithm
    void enhanceEdges();        // Implements Convolution Matrix

    // --- File Operations ---
    void restoreOriginalImage();
    void saveImage();
    void discardImage();

private:
    /** Initializes the User Interface widgets and layouts. */
    void setupUI();

    /** Helper function to convert a QImage to Grayscale. */
    QImage toGrayscale(const QImage &image);

    static const int DESIRED_HEIGHT = 600;

    // UI Elements
    QWidget *mainWidget;
    QLabel imageLabel;
    QPushButton importImageButton;
    QPushButton effectButton;
    QPushButton optionButton;

    // Data containers
    QImage originalImage; // Stores the raw imported image for restoration
    QImage currentImage;  // Stores the currently modified version
};

#endif //DITHERINGAPP_H