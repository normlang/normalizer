#include <settings/Settings.h>

class TestSettings : public Settings {

protected:
    void setValue(const QString& key, const QVariant& value) override;
    QVariant value(const QString& key, const QVariant& defaultValue = {}) const override;

    void setList(const QString& key, const QVariantList& list) override;
    QVariantList list(const QString& key) const override;

    bool contains(const QString& key) const override;
    void remove(const QString& key) override;

private:
    QHash<QString, QVariant> m_settings;
};
