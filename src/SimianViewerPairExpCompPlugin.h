#pragma once

#include "SimianViewerPairExpCompOptionsAction.h"
#include "SimianViewerPairExpCompWidget.h"

#include <ViewPlugin.h>

#include <QVariantMap>

#include <string>

namespace mv
{
	class CoreInterface;
}

/**
 * Displays pairwise differential-expression statistics for two species.
 * The embedded chart reports cluster selections back to the corresponding
 * parent point dataset.
 */
class SimianViewerPairExpCompPlugin : public mv::plugin::ViewPlugin
{
	Q_OBJECT

public:
	SimianViewerPairExpCompPlugin(const mv::plugin::PluginFactory* factory);
	~SimianViewerPairExpCompPlugin() override = default;

	void init() override;

	mv::CoreInterface* getCore() { return _core; }
	SimianViewerPairExpCompWidget& getBarChartWidget() { return _viewer; }
	SimianViewerPairExpCompOptionsAction& getSimianViewerPairExpCompOptionsAction() { return _optionsAction; }

	/** Load the plugin state from its serialized representation. */
	void fromVariantMap(const QVariantMap& variantMap) override;

	/** Return the serialized plugin state. */
	QVariantMap toVariantMap() const override;

private:
	void publishSelectionSpecies1(std::string clusterName);
	void publishSelectionSpecies2(std::string clusterName);
	void clusterSelection(std::string clusterName);

	SimianViewerPairExpCompWidget _viewer;
	SimianViewerPairExpCompOptionsAction _optionsAction;
};

/** Factory for the pairwise differential-expression view. */
class SimianViewerPairExpCompPluginFactory : public mv::plugin::ViewPluginFactory
{
	Q_INTERFACES(mv::plugin::ViewPluginFactory mv::plugin::PluginFactory)
	Q_OBJECT
	Q_PLUGIN_METADATA(IID "nl.tudelft.SimianViewerPairExpCompPlugin" FILE "SimianViewerPairExpCompPlugin.json")

public:
	SimianViewerPairExpCompPluginFactory();
	~SimianViewerPairExpCompPluginFactory() override = default;

	mv::plugin::ViewPlugin* produce() override;
	mv::DataTypes supportedDataTypes() const override;
	mv::gui::PluginTriggerActions getPluginTriggerActions(const mv::Datasets& datasets) const override;
};
