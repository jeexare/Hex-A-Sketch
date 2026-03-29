// Checked by _______ TODOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "qpushbutton.h"
#include "model.h"
#include <QColorDialog>
#include <QMainWindow>
#include "newspritedialog.h"
#include <QTimer>

using std::vector;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

/**
 * @brief The MainWindow class - This handles all of the logic to the View.
 * The MainWindow has a Model and a Canvas and handles the communication
 * between the two accordingly.
 *
 * @authors Adlyn Holmes and Gabriela Rubio
 * @version 03/23/2026 TODOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief MainWindow - Constructor for the View.
     *
     * @param parent - Pointer provided by Qt.
     */
    MainWindow(Model *model, QWidget *parent = nullptr);

    /**
     * @brief ~MainWindow - Destructor for the MainWindow View.
     */
    ~MainWindow();

    /**
     * @brief color - The active color. Given by the QColorDialog.
     * Will set the color for the pen on the canvas, as well as in the colorPreview.
     * Default is black, rgba(0,0,0,255).
     */
    QColor color;

private slots:
    /**
     * @brief on_selectColor_clicked - Opens the QColorDialog when selectColorButton is clicked.
     * Also updates the canvas pen color, and the colorPreview label background.
     */
    void on_selectColor_clicked();

    /**
     * @brief updatePixel - Slot to receive a signal from
     * the Model to notify that something changed (was drawn).
     * The Canvas is then prompted for the new QImage to display in the View.
     */
    void updatePixel();

    /**
     * @brief showPopup - Shows the newSpriteDialog popup prompting the user
     * for an imageSize.
     */
    void showPopup();

    /**
     * @brief newProject - Creates a new sprite project, resetting the model
     * and canvas, and initializing the imageSize.
     *
     * @param valueImageSize - The value to set the imageSize for the new project.
     */
    void newProject(int valueImageSize);

    /**
     * @brief on_pushButton_clicked - Adds a new frame/image to the ScrollArea.
     */
    void on_addFrameButton_clicked();

    /**
     * @brief loadPixel - Draws the pixel on the canvas and stores the frames in their vectors.
     * @param color - The color for the pixel.
     * @param point - The pixel being drawn.
     */
    void loadPixel(QColor color, QPoint point);

signals:

    /**
     * @brief saveButtonClickedSignal - Sends a signal when the "save"
     * button is clicked.
     *
     * @param directory - The directory of the file to save.
     */
    void saveButtonClickedSignal(QString directory);

    /**
     * @brief loadButtonClickedSignal - Sends a signal when the "load"
     * button is clicked.
     *
     * @param fileContent - The content of the file to parse.
     */
    void loadButtonClickedSignal(const QByteArray &fileContent);

    /**
     * @brief newFrameButtonClickedSignal - Signal to notify the
     * Model that a new frame is added to the animation.
     */
    void newFrameButtonClickedSignal();

    /**
     * @brief deleteFrameSignal - Signal to notify the Model
     * that a frame is deleted from the animation.
     * Frames are deleted using the delete key while actively
     * selecting a frame in the ScrollArea.
     */
    void deleteFrameSignal();

    /**
     * @brief changeFrameSignal - Notifies the Model to change the
     * currently selected Frame.
     *
     * @param currFrameIndex - The index of the newly selected current frame.
     */
    void changeFrameSignal(int currFrameIndex);

    /**
     * @brief changeCanvasFrameSignal - Notifies the Canvas to change the
     * currently selected Frame.
     *
     * @param image - The QImage of the currently selected frame to send to the Canvas.
     */
    void changeCanvasFrameSignal(QImage image);

    /**
     * @brief updatePixelSignal - Notifies the Model to update a pixel in the current frame.
     *
     * @param color - The color the point will be set to.
     * @param point - The point to be updated.
     */
    void updatePixelSignal(QColor color, QPoint point);


    /**
     * @brief newImageSizeSignal - Sends the imageSize value that the user selects
     * from the popup window to the model.
     * @param imageSize - The value of the sprite image size (8x8, 16x16, 32x32, 64x64, 128x128).
     */
    void newImageSizeSignal(int imageSize);

    /**
     * @brief on_horizontalMirrorButton_clicked - Signal to change the toggle status
     * of the horizontal mirror button brush tool.
     */
    void on_horizontalMirrorButton_clicked();

private:
    /**
     * @brief ui - ui pointer provided by Qt.
     */
    Ui::MainWindow *ui;

    /**
     * @brief popup - Popup window to ask the user for the imageSize upon new creation.
     */
    newSpriteDialog* popup;

    /**
     * @brief timer - The timer that controls the animation preview. The FPS are
     * updated in the view via a slider.
     */
    QTimer* timer;

    /**
     * @brief currPreviewIndex - The index the preview is currently at while looping.
     */
    size_t currPreviewIndex = 0;

    /**
     * @brief canvasSize - The size of the Canvas display size.
     */
    int const canvasSize = 512;

    /**
     * @brief imageSize - The size of the sprite image (e.g., 16x16, 8x8 pixels).
     */
    int imageSize;

    /**
     * @brief penCursor - Contains an icon to represent the user's drawing state: drawing.
     */
    QCursor penCursor;

    /**
     * @brief eraserCursor - Contains an icon to represent the user's drawing state: erasing.
     */
    QCursor eraserCursor;

    /**
     * @brief frames - Stores the frames to display in the ScrollArea, in combination
     * with transparent buttons.
     */
    vector<QImage> frames;

    /**
     * @brief frameButtons - Stores the buttons corresponding to each frame in the ScrollArea.
     * These buttons are stacked with QImages to represent the frames.
     */
    vector<QPushButton*> frameButtons;

    /**
     * @brief currFrameIndex - The index of the currently selected frame displayed onto the Canvas.
     */
    int currFrameIndex;

    /**
     * @brief preview - The preview to display in the top-right corner.
     */
    QImage preview;

    /**
     * @brief penButtonClicked - Slot that selects the pen tool
     * to enable drawing.
     */
    void penButtonClicked();

    /**
     * @brief eraserButtonClicked - Slot that selects the eraser tool
     * to enable erasing (removes pixels).
     */
    void eraserButtonClicked();

    /**
     * @brief horizontalMirrorButtonClicked - Slot that selects the horizontal
     * mirror brush tool to enable drawing symmetrically horizontally.
     *
     * @param toggled - Whether or not the button is toggled on or off.
     */
    void horizontalMirrorButtonClicked(bool toggled);

    /**
     * @brief verticalMirrorButtonClicked - Slot that selects the vertical
     * mirror brush tool to enable drawing symmetrically vertically.
     *
     * @param toggled - Whether or not the button is toggled on or off.
     */
    void verticalMirrorButtonClicked(bool toggled);

    /**
     * @brief selectColorButtonClicked - Slot that displays the QColorDialog
     * to select a new color.
     */
    void selectColorButtonClicked();

    /**
     * @brief onionSkinClicked - Enables or disables the onion skin extra feature
     * according to if it is currently active or not.
     *
     * @param selected - Determines status of the onion skin check box.
     */
    void onionSkinClicked(bool selected);

    /**
     * @brief onionSkinValueChanged - Slot that updates the opacity of the
     * onion skin feature once the slider is changed in the view.
     * Default onion skin opacity is set to 50%.
     *
     * @param value - New value of the onion skin opacity.
     */
    void onionSkinValueChanged(int value);

    /**
     * @brief updateOnionSkin - Updates the onion skin image in the canvas.
     */
    void updateOnionSkin();

    /**
     * @brief previewFullSizeClicked - Changes the preview in the top-right
     * corner to switch between actual size of the sprite and the zommed-in
     * version of it.
     *
     * @param scale - The scaling factor to change the sprite's display size.
     */
    void previewFullSizeClicked(int scale);

    /**
     * @brief saveButtonClicked - Slot that sends a signal to the Model to
     * save the sprite.
     */
    void saveButtonClicked();

    /**
     * @brief loadButtonClicked - Slot to open the File dialog and sends a
     * signal to the Model to handle loading a JSON into the view.
     */
    void loadButtonClicked();

    /**
     * @brief newButtonClicked - Calls the constructor to build a new Model and
     * Canvas. This clears the current sprite from existence to create a new one.
     */
    void newButtonClicked();

    /**
     * @brief newFrameButtonClicked - Slot to send a signal to the Model to add
     * a new frame to the animation. Also adds a new frame to the ScrollArea in the
     * view.
     */
    void newFrameButtonClicked();

    /**
     * @brief frameButtonClicked - Updates the currently selected frame to display
     * onto the canvas. Emits a signal to display QImage from the Canvas to display and updates
     * the current frame in the Model.
     */
    void frameButtonClicked();

    /**
     * @brief deleteFrame - Deletes the currently selected frame from the view
     * and the Model.
     */
    void deleteFrame();

protected:
    /**
     * @brief keyPressEvent - Listens for the delete key to delete a frame in
     * the ScrollArea.
     * @param event - The event to listen to the delete key being pressed.
     */
    void keyPressEvent(QKeyEvent *event) override;
};
#endif // MAINWINDOW_H
