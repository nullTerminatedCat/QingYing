#include "SupportDialog.h"
#include "Icons.h"
#include "Theme.h"

#include <QCoreApplication>
#include <QEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QPointer>
#include <QPushButton>
#include <QScreen>
#include <QVBoxLayout>

void SupportDialog::showWindow()
{
    static QPointer<SupportDialog> dialog;
    if (!dialog) {
        dialog = new SupportDialog;
        dialog->setAttribute(Qt::WA_DeleteOnClose);
    }
    dialog->showNormal();
    dialog->raise();
    dialog->activateWindow();
}

SupportDialog::SupportDialog()
{
    setWindowIcon(appIcon());
    setWindowFlag(Qt::WindowContextHelpButtonHint, false);
    Theme::setSheet(this, QStringLiteral(R"(
        QDialog { background: #F6F7FB; }
        QLabel { color: #6E6E73; font-size: 13px; }
        QLabel#title { color: #1C1C1E; font-size: 20px; font-weight: 600; }
        QPushButton { background: #FFFFFF; border: 1px solid rgba(0,0,0,30); border-radius: 8px;
            padding: 5px 16px; font-size: 13px; color: #1C1C1E; min-height: 20px; }
        QPushButton:hover { background: #F0F2FA; }
    )"));

    auto* layout = new QVBoxLayout(this);
    layout->setSizeConstraint(QLayout::SetFixedSize);
    layout->setContentsMargins(20, 16, 20, 16);
    layout->setSpacing(4);
    m_title = new QLabel;
    m_title->setObjectName(QStringLiteral("title"));
    layout->addWidget(m_title);
    m_description = new QLabel;
    layout->addWidget(m_description);
    layout->addSpacing(8);

    m_code = new QLabel;
    m_code->setAlignment(Qt::AlignCenter);
    const QPixmap code(QStringLiteral(":/sponsor/wechat-pay.jpg"));
    if (!code.isNull()) {
        const int height = qBound(240, screen()->availableGeometry().height() - 210, 424);
        m_code->setFixedSize(code.size().scaled(312, height, Qt::KeepAspectRatio));
        m_code->setScaledContents(true);
        m_code->setPixmap(code);
    } else {
        m_code->setMinimumHeight(100);
    }
    layout->addWidget(m_code, 0, Qt::AlignCenter);
    layout->addSpacing(8);

    auto* footer = new QHBoxLayout;
    m_hint = new QLabel;
    footer->addWidget(m_hint, 1);
    m_close = new QPushButton;
    m_close->setCursor(Qt::PointingHandCursor);
    connect(m_close, &QPushButton::clicked, this, &QDialog::close);
    footer->addWidget(m_close);
    layout->addLayout(footer);
    retranslate();
}

void SupportDialog::changeEvent(QEvent* event)
{
    QDialog::changeEvent(event);
    if (event->type() == QEvent::LanguageChange) retranslate();
}

void SupportDialog::retranslate()
{
    setWindowTitle(QCoreApplication::translate("QingYing", "青影 · 赞赏支持"));
    m_title->setText(QCoreApplication::translate("QingYing", "请我喝杯咖啡"));
    m_description->setText(QCoreApplication::translate("QingYing", "赞赏完全自愿，不影响任何功能的使用。"));
    if (m_code->pixmap().isNull()) {
        m_code->setText(QCoreApplication::translate("QingYing", "收款码加载失败，请重新下载完整程序。"));
    } else {
        m_code->setAccessibleName(QCoreApplication::translate("QingYing", "微信支付收款码，5 元"));
        m_hint->setText(QCoreApplication::translate("QingYing", "微信扫一扫 · 固定 5 元"));
    }
    m_close->setText(QCoreApplication::translate("QingYing", "关闭"));
}
