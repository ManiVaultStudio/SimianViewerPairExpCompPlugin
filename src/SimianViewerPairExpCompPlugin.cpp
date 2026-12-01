#include "SimianViewerPairExpCompPlugin.h"

#include <ClusterData/ClusterData.h>
#include <PointData/PointData.h>
#include <actions/PluginTriggerAction.h>

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>

#include <cstdint>
#include <vector>

using namespace mv;

Q_PLUGIN_METADATA(IID "nl.tudelft.SimianViewerPairExpCompPlugin")

SimianViewerPairExpCompPlugin::SimianViewerPairExpCompPlugin(const plugin::PluginFactory* factory) :
	plugin::ViewPlugin(factory),
	_optionsAction(*this)
{
	setSerializationName("SimianViewerPairExpComp");
}

void SimianViewerPairExpCompPlugin::init()
{
	connect(&_viewer, &SimianViewerPairExpCompWidget::widgetInitialized, &_optionsAction, &SimianViewerPairExpCompOptionsAction::initLoader);
	connect(&_viewer, &SimianViewerPairExpCompWidget::passSelectionSpecies1ToQt, this, &SimianViewerPairExpCompPlugin::publishSelectionSpecies1);
	connect(&_viewer, &SimianViewerPairExpCompWidget::passSelectionSpecies2ToQt, this, &SimianViewerPairExpCompPlugin::publishSelectionSpecies2);
	connect(&_viewer, &SimianViewerPairExpCompWidget::crossspeciesclusterSelection, this, &SimianViewerPairExpCompPlugin::clusterSelection);

	_viewer.setPage(":SimianViewerPairExpComp/SimianViewerPairExpComp_viewer/SimianViewerPairExpComp_viewer.html", "qrc:/SimianViewerPairExpComp/SimianViewerPairExpComp_viewer/");
	_viewer.setContentsMargins(0, 0, 0, 0);
	_viewer.layout()->setContentsMargins(0, 0, 0, 0);

	// Retain the options shortcut as a child of the view widget.
	[[maybe_unused]] auto optionsShortcut = _optionsAction.getdeStatsDataset1SelectionAction().createCollapsedWidget(&getWidget());

	// Keep the toolbar container in the layout to preserve the established view geometry.
	auto topToolbarWidget = new QWidget();
	auto topToolbarLayout = new QHBoxLayout(topToolbarWidget);
	topToolbarLayout->setContentsMargins(0, 0, 0, 0);
	topToolbarLayout->setSpacing(0);
	topToolbarLayout->addStretch(0);
	topToolbarWidget->setAutoFillBackground(true);

	auto layout = new QVBoxLayout();
	layout->setContentsMargins(0, 0, 0, 0);
	layout->setSpacing(0);
	layout->addWidget(topToolbarWidget);
	layout->addWidget(&_viewer, 1);
	getWidget().setLayout(layout);

	_optionsAction.initLoader();
}

void SimianViewerPairExpCompPlugin::publishSelectionSpecies1(std::string clusterName)
{
	const auto selectedDataset = _optionsAction.getdeStatsDataset1SelectAction().getCurrentDataset();
	const auto clusterDataset = mv::data().getDataset<Clusters>(selectedDataset.getDatasetId());
	std::vector<std::uint32_t> selectedIndices;

	for (const auto& cluster : clusterDataset->getClusters())
	{
		if (cluster.getName() == QString::fromStdString(clusterName))
		{
			for (const auto& index : cluster.getIndices())
				selectedIndices.push_back(index);
		}
	}

	clusterDataset->getParent()->setSelectionIndices(selectedIndices);
	events().notifyDatasetDataSelectionChanged(clusterDataset->getParent());
}

void SimianViewerPairExpCompPlugin::clusterSelection(std::string clusterName)
{
	_optionsAction.getSelectedCrossspeciesclusterFlag() = false;
	_optionsAction.getSelectedCrossspeciescluster().setString(QString::fromStdString(clusterName));
}

void SimianViewerPairExpCompPlugin::publishSelectionSpecies2(std::string clusterName)
{
	const auto selectedDataset = _optionsAction.getdeStatsDataset2SelectAction().getCurrentDataset();
	const auto clusterDataset = mv::data().getDataset<Clusters>(selectedDataset.getDatasetId());
	std::vector<std::uint32_t> selectedIndices;

	for (const auto& cluster : clusterDataset->getClusters())
	{
		if (cluster.getName() == QString::fromStdString(clusterName))
		{
			for (const auto& index : cluster.getIndices())
				selectedIndices.push_back(index);
		}
	}

	clusterDataset->getParent()->setSelectionIndices(selectedIndices);
	events().notifyDatasetDataSelectionChanged(clusterDataset->getParent());
}

void SimianViewerPairExpCompPlugin::fromVariantMap(const QVariantMap& variantMap)
{
	plugin::ViewPlugin::fromVariantMap(variantMap);
	_optionsAction.fromParentVariantMap(variantMap);
}

QVariantMap SimianViewerPairExpCompPlugin::toVariantMap() const
{
	auto variantMap = plugin::ViewPlugin::toVariantMap();
	_optionsAction.insertIntoVariantMap(variantMap);
	return variantMap;
}

SimianViewerPairExpCompPluginFactory::SimianViewerPairExpCompPluginFactory()
{
	setIconByName("chart-bar");
}

plugin::ViewPlugin* SimianViewerPairExpCompPluginFactory::produce()
{
	return new SimianViewerPairExpCompPlugin(this);
}

DataTypes SimianViewerPairExpCompPluginFactory::supportedDataTypes() const
{
	return {};
}

gui::PluginTriggerActions SimianViewerPairExpCompPluginFactory::getPluginTriggerActions(const Datasets& datasets) const
{
	gui::PluginTriggerActions pluginTriggerActions;

	const auto getInstance = [this]() -> SimianViewerPairExpCompPlugin* {
		return dynamic_cast<SimianViewerPairExpCompPlugin*>(plugins().requestPlugin(getKind()));
	};

	if (PluginFactory::areAllDatasetsOfTheSameType(datasets, PointType) && datasets.count() >= 1 && datasets.first()->getDataType() == PointType)
	{
		auto pluginTriggerAction = new gui::PluginTriggerAction(const_cast<SimianViewerPairExpCompPluginFactory*>(this), this, "SimianViewerPairExpComp viewer", "Load dataset in SimianViewerPairExpComp viewer", util::StyledIcon("chart-bar"), [getInstance, datasets](gui::PluginTriggerAction&) {
			for (auto dataset : datasets)
				getInstance()->loadData(Datasets({ dataset }));
		});

		pluginTriggerActions << pluginTriggerAction;
	}

	return pluginTriggerActions;
}
