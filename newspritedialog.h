// Checked by _______ TODOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO
#ifndef NEWSPRITEDIALOG_H
#define NEWSPRITEDIALOG_H

#include <QDialog>

namespace Ui {
class newSpriteDialog;
}

/**
 * @brief The newSpriteDialog class - This is a modal popup window that prompts
 * the user to choose the size for their sprite (8x8, 16x16, 32x32, 64x64, 128x128).
 *
 * @authors Adlyn Holmes and Gabriela Rubio
 * @version 03/26/2026 TODOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO
 */

class newSpriteDialog : public QDialog
{
    Q_OBJECT

public:
    /**
     * @brief newSpriteDialog - Constructor for the popup window.
     * @param parent - Provided by Qt.
     */
    explicit newSpriteDialog(QWidget *parent = nullptr);

    /**
     * @brief ~newSpriteDialog - Destructor for the popup window.
     */
    ~newSpriteDialog();

signals:
    /**
     * @brief createNewProjectSignal - Send the selected imageSize data to the
     * MainWindow.
     *
     * @param imageSize - The selected imageSize (8x8, 16x16, 32x32, 64x64, 128x128) by the user.
     */
    void createNewProjectSignal(int imageSize);

private slots:
    /**
     * @brief on_buttonBox_accepted - When the "Ok" button is clicked,
     * emits createNewProjectSignal, sending the imageSize data to the view.
     * Otherwise, if rejected, the default size of the Canvas is set to 32x32.
     *
     * @param result - The result of accepting (1) or rejecting (0) the popup window.
     */
    void on_newSpriteDialog_finished(int result);

private:
    /**
     * @brief ui - Provided by Qt.
     */
    Ui::newSpriteDialog *ui;
};

#endif // NEWSPRITEDIALOG_H
