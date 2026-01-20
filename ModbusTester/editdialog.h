#ifndef EDITDIALOG_H
#define EDITDIALOG_H

#include <QDialog>

QT_BEGIN_NAMESPACE

namespace Ui {
    class EditDialog;
}

QT_END_NAMESPACE

class EditDialog : public QDialog{
    Q_OBJECT

public:

	struct Data {
		QString name;
		QString unit;
		QString deviceClass;
		QString id;
		QString uniqueId;
		double scaleFactor;
		int registerAddress;
		QString dataType;
	};

	explicit EditDialog(QWidget* parent = nullptr);
	
	EditDialog(const QString& name, const QString& unit, const QString& deviceClass,
		const QString& id, const QString& uniqueId, double scaleFactor,
		int registerAddress, const QString& dataType);

	~EditDialog() override = default;
	
	void setData(const QString& name, const QString& unit, const QString& deviceClass,
		const QString& id, const QString& uniqueId, double scaleFactor,
		int registerAddress, const QString& dataType);

	Data data() const;
private:
	void initActions();

	Ui::EditDialog* m_ui = nullptr;
};

#endif
