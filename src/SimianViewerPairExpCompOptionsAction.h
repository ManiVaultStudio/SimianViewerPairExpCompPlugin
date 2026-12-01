#pragma once

#include <actions/Actions.h>
#include <actions/DatasetPickerAction.h>
#include <actions/WidgetAction.h>

#include <cstdint>
#include <map>
#include <string>

#include <QVariantMap>

class SimianViewerPairExpCompPlugin;

/** Values associated with a cluster while building the chart's input data. */
struct speciesStorage
{
	std::string clusterName;
	std::string species1deStatsCount;
	std::string species2deStatsCount;
	std::string deStatsColor;
};

/**
 * Owns the datasets and display options used by the pairwise comparison view.
 * The selected point datasets are expected to have parent cluster datasets.
 */
class SimianViewerPairExpCompOptionsAction : public mv::gui::WidgetAction
{
public:
	class deStatsDataset1SelectionAction : public mv::gui::WidgetAction
	{
	protected:
		class Widget : public mv::gui::WidgetActionWidget
		{
		public:
			Widget(QWidget* parent, deStatsDataset1SelectionAction* action);
		};

		QWidget* getWidget(QWidget* parent, const std::int32_t& widgetFlags) override;

	public:
		explicit deStatsDataset1SelectionAction(SimianViewerPairExpCompOptionsAction& optionsAction);

	private:
		SimianViewerPairExpCompOptionsAction& _optionsAction;
	};

	class Widget : public mv::gui::WidgetActionWidget
	{
	public:
		Widget(QWidget* parent, SimianViewerPairExpCompOptionsAction* action);
	};

	QWidget* getWidget(QWidget* parent, const std::int32_t& widgetFlags) override;

	explicit SimianViewerPairExpCompOptionsAction(SimianViewerPairExpCompPlugin& plugin);

	void initLoader();

	mv::gui::DatasetPickerAction& getdeStatsDataset1SelectAction() { return _dataset1Action; }
	mv::gui::DatasetPickerAction& getdeStatsDataset2SelectAction() { return _dataset2Action; }
	deStatsDataset1SelectionAction& getdeStatsDataset1SelectionAction() { return _datasetSelectionAction; }
	mv::gui::StringAction& getGeneName() { return _geneNameAction; }
	mv::gui::StringAction& getSelectedCrossspeciescluster() { return _selectedCrossspeciescluster; }
	mv::gui::StringAction& getSpecies1Name() { return _species1Name; }
	mv::gui::StringAction& getSpecies2Name() { return _species2Name; }
	bool& getSelectedCrossspeciesclusterFlag() { return _selectedCrossspeciesclusterFlag; }
	mv::gui::ColorAction& getSelectionColorAction() { return _selectionColorAction; }

	/** Restore the options from serialized state. */
	void fromVariantMap(const QVariantMap& variantMap) override;

	/** Serialize the current options. */
	QVariantMap toVariantMap() const override;

private:
	void updateData();

	SimianViewerPairExpCompPlugin& _plugin;
	mv::gui::DatasetPickerAction _dataset1Action;
	mv::gui::DatasetPickerAction _dataset2Action;
	deStatsDataset1SelectionAction _datasetSelectionAction;
	std::map<std::string, speciesStorage> _deStatsDataStorage;
	mv::gui::StringAction _species1Name;
	mv::gui::StringAction _species2Name;
	mv::gui::StringAction _selectedCrossspeciescluster;
	mv::gui::ColorAction _selectionColorAction;
	bool _selectedCrossspeciesclusterFlag;
	mv::gui::StringAction _geneNameAction;
};
