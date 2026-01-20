#include "editdialog.h"
#include "ui_editdialog.h"

#include <QDialogButtonBox>

EditDialog::EditDialog(QWidget* parent) 
	: QDialog(parent)
	, m_ui(new Ui::EditDialog) {
	m_ui->setupUi(this);
	initActions();
}

EditDialog::EditDialog(const QString& name, const QString& unit, const QString& deviceClass,
	const QString& id, const QString& uniqueId, double scaleFactor,
	int registerAddress, const QString& dataType) 
	: m_ui(new Ui::EditDialog){
	m_ui->setupUi(this);
	setData(name, unit, deviceClass, id, uniqueId, scaleFactor, registerAddress, dataType);
	initActions();
}

void EditDialog::setData(const QString& name, const QString& unit, const QString& deviceClass,
	const QString& id, const QString& uniqueId, double scaleFactor,
	int registerAddress, const QString& dataType) {
	m_ui->name->setText(name.toLower());
	m_ui->unit->setCurrentText(unit);
	m_ui->device_class->setCurrentText(deviceClass);
	m_ui->id->setText(id.toLower());
	m_ui->unique_id->setText(uniqueId.toLower());
	m_ui->scale_factor->setValue(scaleFactor);
	m_ui->reg->setValue(registerAddress);
	m_ui->data_type->setCurrentText(dataType);
}

EditDialog::Data EditDialog::data() const {
	Data data;
	data.name = m_ui->name->text().toLower();
	data.unit = m_ui->unit->currentText();
	data.deviceClass = m_ui->device_class->currentText();
	data.id = m_ui->id->text().toLower();
	data.uniqueId = m_ui->unique_id->text().toLower();
	data.scaleFactor = m_ui->scale_factor->value();
	data.registerAddress = m_ui->reg->value();
	data.dataType = m_ui->data_type->currentText();
	return data;
}

void EditDialog::initActions() {
	connect(m_ui->buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
	connect(m_ui->buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}