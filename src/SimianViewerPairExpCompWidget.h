#pragma once

#include <widgets/WebWidget.h>

#include <QList>
#include <QString>

#include <string>

class SimianViewerPairExpCompWidget;

/** Exposes the chart's Qt signals and slots to its embedded JavaScript page. */
class SimianViewerPairExpCompCommunicationObject : public mv::gui::WebCommunicationObject
{
	Q_OBJECT

public:
	explicit SimianViewerPairExpCompCommunicationObject(SimianViewerPairExpCompWidget* parent);

signals:
	void qt_setData(QString data);
	void qt_setSelectedCrossspeciescluster(QString data);
	void qt_addAvailableData(QString name);
	void qt_updateSelectionColor(QString data);

public slots:
	void js_passSelectionSpecies1ToQt(QString data);
	void js_passSelectionSpecies2ToQt(QString data);
	void js_crossspeciesclusterSelection(QString data);

private:
	SimianViewerPairExpCompWidget* _parent;
};

/** Hosts the chart page and queues messages until its WebChannel is ready. */
class SimianViewerPairExpCompWidget : public mv::gui::WebWidget
{
	Q_OBJECT

public:
	SimianViewerPairExpCompWidget();
	~SimianViewerPairExpCompWidget() override = default;

	void addDataOption(const QString option);
	void setData(std::string visDataContent);
	void setSelectedCrossspeciescluster(QString visDataContent);
	void updateSelectionColor(QString visColorContent);
	// These are ordinary C++ entry points called by the communication object.
	void js_passSelectionSpecies1ToQt(std::string selectedIDs);
	void js_passSelectionSpecies2ToQt(std::string selectedIDs);
	void js_crossspeciesclusterSelection(std::string selectedIDs);

signals:
	void widgetInitialized();
	void passSelectionSpecies1ToQt(std::string selectedIDs);
	void passSelectionSpecies2ToQt(std::string selectedIDs);
	void crossspeciesclusterSelection(std::string selectedIDs);

private slots:
	void initWebPage() override;

private:
	SimianViewerPairExpCompCommunicationObject* _communicationObject = nullptr;
	bool _loaded = false;
	QList<QString> _dataOptionBuffer;
};
