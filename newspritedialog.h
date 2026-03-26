#ifndef NEWSPRITEDIALOG_H
#define NEWSPRITEDIALOG_H

#include <QDialog>

namespace Ui {
class newSpriteDialog;
}

class newSpriteDialog : public QDialog
{
    Q_OBJECT

public:
    explicit newSpriteDialog(QWidget *parent = nullptr);
    ~newSpriteDialog();

private:
    Ui::newSpriteDialog *ui;
};

#endif // NEWSPRITEDIALOG_H
