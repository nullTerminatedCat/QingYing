#pragma once
#include <QAbstractNativeEventFilter>
#include <QKeySequence>
#include <QObject>

class HotkeyManager : public QObject, public QAbstractNativeEventFilter {
    Q_OBJECT
public:
    explicit HotkeyManager(QObject* parent = nullptr);
    ~HotkeyManager() override;

    // 空序列用于解除绑定；注册失败时返回 false，保持未绑定。
    bool setHotkey(const QKeySequence& seq);
    void unregister();
    QKeySequence current() const { return m_seq; }
    bool isRegistered() const { return m_registered; }
    static bool isCombination(const QKeySequence& seq);
    static bool toNative(const QKeySequence& seq, unsigned& mods, unsigned& vk);

    bool nativeEventFilter(const QByteArray& eventType, void* message, qintptr* result) override;

signals:
    void activated();

private:
    static int nextId();
    const int kId;
    bool m_registered = false;
    QKeySequence m_seq;
};
