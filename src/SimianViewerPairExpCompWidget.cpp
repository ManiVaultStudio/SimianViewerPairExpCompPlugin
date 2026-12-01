#include "SimianViewerPairExpCompWidget.h"

#include <QResource>

SimianViewerPairExpCompCommunicationObject::SimianViewerPairExpCompCommunicationObject(SimianViewerPairExpCompWidget* parent) :
	_parent(parent)
{
}

void SimianViewerPairExpCompCommunicationObject::js_passSelectionSpecies1ToQt(QString data)
{
	_parent->js_passSelectionSpecies1ToQt(data.toStdString());
}

void SimianViewerPairExpCompCommunicationObject::js_passSelectionSpecies2ToQt(QString data)
{
	_parent->js_passSelectionSpecies2ToQt(data.toStdString());
}

void SimianViewerPairExpCompCommunicationObject::js_crossspeciesclusterSelection(QString data)
{
	_parent->js_crossspeciesclusterSelection(data.toStdString());
}

SimianViewerPairExpCompWidget::SimianViewerPairExpCompWidget()
{
	Q_INIT_RESOURCE(SimianViewerPairExpComp_viewer_resources);
	_communicationObject = new SimianViewerPairExpCompCommunicationObject(this);
	init(_communicationObject);
	setMinimumHeight(160);
}

void SimianViewerPairExpCompWidget::setData(std::string visDataContent)
{
	emit _communicationObject->qt_setData(QString(visDataContent.c_str()));
}

void SimianViewerPairExpCompWidget::setSelectedCrossspeciescluster(QString visDataContent)
{
	emit _communicationObject->qt_setSelectedCrossspeciescluster(visDataContent);
}

void SimianViewerPairExpCompWidget::js_passSelectionSpecies1ToQt(std::string selectedIDs)
{
	emit passSelectionSpecies1ToQt(selectedIDs);
}

void SimianViewerPairExpCompWidget::js_passSelectionSpecies2ToQt(std::string selectedIDs)
{
	emit passSelectionSpecies2ToQt(selectedIDs);
}

void SimianViewerPairExpCompWidget::js_crossspeciesclusterSelection(std::string selectedIDs)
{
	emit crossspeciesclusterSelection(selectedIDs);
}

void SimianViewerPairExpCompWidget::updateSelectionColor(QString visColorContent)
{
	emit _communicationObject->qt_updateSelectionColor(visColorContent);
}

void SimianViewerPairExpCompWidget::initWebPage()
{
	_loaded = true;

	for (const auto& option : _dataOptionBuffer)
		emit _communicationObject->qt_addAvailableData(option);

	_dataOptionBuffer.clear();
	emit widgetInitialized();
}

void SimianViewerPairExpCompWidget::addDataOption(const QString option)
{
	if (_loaded)
		emit _communicationObject->qt_addAvailableData(option);
	else
		_dataOptionBuffer.append(option);
}
