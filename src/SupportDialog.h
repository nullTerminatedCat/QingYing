#pragma once
#include <QDialog>

class QLabel;
class QPushButton;

class SupportDialog : public QDialog {
public:
    SupportDialog();
    static void showWindow();

protected:
    void changeEvent(QEvent* event) override;

private:
    void retranslate();
    QLabel* m_title;
    QLabel* m_description;
    QLabel* m_code;
    QLabel* m_hint;
    QPushButton* m_close;
};
