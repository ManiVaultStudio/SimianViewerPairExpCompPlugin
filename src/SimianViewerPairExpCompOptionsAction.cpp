#include "SimianViewerPairExpCompOptionsAction.h"
#include "StreamedPointData.h"
#include "SimianViewerPairExpCompPlugin.h"
#include "QtTooltipKit.h"

#include <ClusterData/ClusterData.h>
#include <PointData/PointData.h>

#include <QColor>
#include <QComboBox>
#include <QFormLayout>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QString>

#include <algorithm>
#include <string>
#include <vector>

using namespace mv;
using namespace mv::gui;

SimianViewerPairExpCompOptionsAction::SimianViewerPairExpCompOptionsAction(SimianViewerPairExpCompPlugin& plugin) :
	WidgetAction(&plugin, "SimianViewerPairExpCompPlugin"),
	_plugin(plugin),
	_dataset1Action(this, "DE Dataset1"),
	_dataset2Action(this, "DE Dataset2"),
	_datasetSelectionAction(*this),
	_species1Name(this, "Species1Name"),
	_species2Name(this, "Species2Name"),
	_selectedCrossspeciescluster(this, "Selected CrossSpecies Cluster"),
	_selectionColorAction(this, "Selection color"),
	_geneNameAction(this, "SelectedID")
{
	setSerializationName("PopPyramidSettings");
	_dataset1Action.setSerializationName("Species1(X-axis)");
	_dataset2Action.setSerializationName("Species2(Y-axis)");
	_geneNameAction.setSerializationName("Gene");
	_species1Name.setSerializationName("Species1Name");
	_species2Name.setSerializationName("Species2Name");
	_selectedCrossspeciescluster.setSerializationName("Selected CrossSpecies Cluster");
	_selectionColorAction.setSerializationName("SelectionColor");
	_dataset1Action.setIconByName("database");
	qttooltipkit::set(_dataset1Action, tr("First species statistics"),
		tr("Select the differential-expression dataset for the species shown on the X axis."));
	_dataset2Action.setIconByName("database");
	qttooltipkit::set(_dataset2Action, tr("Second species statistics"),
		tr("Select the differential-expression dataset for the species shown on the Y axis."));
	qttooltipkit::set(_geneNameAction, tr("Gene"),
		tr("Choose the gene whose differential-expression values are displayed."));
	qttooltipkit::set(_species1Name, tr("First species label"),
		tr("Set the label used for the first species in the comparison chart."));
	qttooltipkit::set(_species2Name, tr("Second species label"),
		tr("Set the label used for the second species in the comparison chart."));
	_selectionColorAction.setIconByName("palette");
	qttooltipkit::set(_selectionColorAction, tr("Selection color"),
		tr("Choose the color used to highlight the selected cross-species cluster."));
	qttooltipkit::set(_selectedCrossspeciescluster, tr("Selected cross-species cluster"),
		tr("The cluster currently highlighted in the comparison chart."));

	const auto isDifferentialExpressionDataset = [](mv::Dataset<DatasetImpl> dataset) {
		return dataset->getDataType() == PointType && dataset->getGuiName().toStdString().find("DE_Statistics") != std::string::npos;
	};
	_dataset1Action.setFilterFunction(isDifferentialExpressionDataset);
	_dataset2Action.setFilterFunction(isDifferentialExpressionDataset);

	_geneNameAction.setString("A1BG");
	_species1Name.setString("Species1");
	_species2Name.setString("Species2");
	_selectedCrossspeciesclusterFlag = true;
	_selectedCrossspeciescluster.setString("");
	const auto updateDataset1 = [this]()
	{
		if (_dataset1Action.getCurrentDataset().isValid() && _dataset2Action.getCurrentDataset().isValid())
		{
			updateData();
		}
	};

	const auto updateDataset2 = [this]()
	{
		if (_dataset1Action.getCurrentDataset().isValid() && _dataset2Action.getCurrentDataset().isValid())
		{
			updateData();
		}
		// Preserve the existing extra refresh when the second dataset is picked.
		updateData();
	};

	const auto updateGeneName = [this]()
	{
		if (_dataset1Action.getCurrentDataset().isValid() && _dataset2Action.getCurrentDataset().isValid())
		{
			updateData();
		}
	};

	const auto updateSpecies1Name = [this]()
	{
		if (_dataset1Action.getCurrentDataset().isValid() && _dataset2Action.getCurrentDataset().isValid())
		{
			updateData();
		}
	};
	const auto updateSpecies2Name = [this]()
	{
		if (_dataset1Action.getCurrentDataset().isValid() && _dataset2Action.getCurrentDataset().isValid())
		{
			updateData();
		}
	};

	const auto updateSelectedCrossspeciescluster = [this]()
	{
		if (_selectedCrossspeciesclusterFlag)
		{
			_plugin.getBarChartWidget().setSelectedCrossspeciescluster(_selectedCrossspeciescluster.getString());
		}
		_selectedCrossspeciesclusterFlag = true;
	};

	const auto updateSelectionColor = [this]()
	{
		if (_selectionColorAction.getColor().isValid())
		{
			const QColor color = _selectionColorAction.getColor();
			const QString hexValueColor = "#" + QString::number(color.red(), 16).rightJustified(2, '0')
				+ QString::number(color.green(), 16).rightJustified(2, '0')
				+ QString::number(color.blue(), 16).rightJustified(2, '0');

			_plugin.getBarChartWidget().updateSelectionColor(hexValueColor);
		}
	};

	connect(&_selectionColorAction, &ColorAction::colorChanged, this, updateSelectionColor);
	connect(&_geneNameAction, &StringAction::stringChanged, this, updateGeneName);
	connect(&_species1Name, &StringAction::stringChanged, this, updateSpecies1Name);
	connect(&_species2Name, &StringAction::stringChanged, this, updateSpecies2Name);
	connect(&_selectedCrossspeciescluster, &StringAction::stringChanged, this, updateSelectedCrossspeciescluster);

	connect(&_dataset1Action, &DatasetPickerAction::datasetPicked, this, updateDataset1);

	connect(&_dataset2Action, &DatasetPickerAction::datasetPicked, this, updateDataset2);
}
QWidget* SimianViewerPairExpCompOptionsAction::getWidget(QWidget* parent, const std::int32_t&)
{
	return new Widget(parent, this);
}

QWidget* SimianViewerPairExpCompOptionsAction::deStatsDataset1SelectionAction::getWidget(QWidget* parent, const std::int32_t&)
{
	return new Widget(parent, this);
}

SimianViewerPairExpCompOptionsAction::Widget::Widget(QWidget* parent, SimianViewerPairExpCompOptionsAction* action) :
	WidgetActionWidget(parent, action)
{
}

void SimianViewerPairExpCompOptionsAction::updateData()
{
	// Each input has one value per cluster. If the selected gene is absent,
	// preserve the current behavior of zeroing the first available dimension.
	auto deStatsDataset1 = mv::data().getDataset<Points>(_dataset1Action.getCurrentDataset().getDatasetId());
	auto clusterDataset1 = mv::data().getDataset<Clusters>(deStatsDataset1->getParent().getDatasetId());
	auto geneNames1 = deStatsDataset1->getDimensionNames();
	std::vector<float> geneColumn1;
	auto it1 = std::find(geneNames1.begin(), geneNames1.end(), _geneNameAction.getString());
	if (it1 == geneNames1.end())
	{
		plugin_point_streaming::copyColumn(deStatsDataset1, geneColumn1, 0);
		std::fill(geneColumn1.begin(), geneColumn1.end(), 0.0);
	}
	else
	{
		auto index = std::distance(geneNames1.begin(), it1);
		plugin_point_streaming::copyColumn(deStatsDataset1, geneColumn1, index);
	}
	auto clusterList1 = clusterDataset1->getClusters();

	auto deStatsDataset2 = mv::data().getDataset<Points>(_dataset2Action.getCurrentDataset().getDatasetId());
	auto clusterDataset2 = mv::data().getDataset<Clusters>(deStatsDataset2->getParent().getDatasetId());
	auto geneNames2 = deStatsDataset2->getDimensionNames();
	std::vector<float> geneColumn2;
	auto it2 = std::find(geneNames2.begin(), geneNames2.end(), _geneNameAction.getString());
	if (it2 == geneNames2.end())
	{
		plugin_point_streaming::copyColumn(deStatsDataset2, geneColumn2, 0);
		std::fill(geneColumn2.begin(), geneColumn2.end(), 0.0);
	}
	else
	{
		auto index = std::distance(geneNames2.begin(), it2);
		plugin_point_streaming::copyColumn(deStatsDataset2, geneColumn2, index);
	}

	auto clusterList2 = clusterDataset2->getClusters();

	// Merge the two cluster lists by name so each chart row contains both species.
	_deStatsDataStorage.clear();
	for (int i = 0; i < clusterList1.size(); i++)
	{
		speciesStorage tempStore;
		tempStore.clusterName = clusterList1.at(i).getName().toStdString();
		tempStore.species1deStatsCount = std::to_string(geneColumn1.at(i));
		tempStore.species2deStatsCount = std::to_string(0);
		tempStore.deStatsColor = clusterList1.at(i).getColor().name().toStdString();
		_deStatsDataStorage.insert(std::pair<std::string, speciesStorage>(clusterList1.at(i).getName().toStdString(), tempStore));
	}
	for (int i = 0; i < clusterList2.size(); i++)
	{
		auto deStatsName = clusterList2.at(i).getName().toStdString();


		auto it = _deStatsDataStorage.find(deStatsName);
		if (it != _deStatsDataStorage.end())
		{
			it->second.species2deStatsCount = std::to_string(geneColumn2.at(i));
		}
		else
		{
			speciesStorage tempStore;
			tempStore.clusterName = clusterList2.at(i).getName().toStdString();
			tempStore.species2deStatsCount = std::to_string(geneColumn2.at(i));
			tempStore.species1deStatsCount = std::to_string(0);
			tempStore.deStatsColor = clusterList2.at(i).getColor().name().toStdString();
			_deStatsDataStorage.insert(std::pair<std::string, speciesStorage>(clusterList2.at(i).getName().toStdString(), tempStore));
		}
	}

	QJsonArray chartData;

	// Keep these property names and numeric count values aligned with the chart's data model.
	for (auto entry = _deStatsDataStorage.rbegin(); entry != _deStatsDataStorage.rend(); ++entry)
	{
		const auto& cluster = entry->second;
		QJsonObject row;
		row.insert("clusterName", QString::fromStdString(cluster.clusterName));
		row.insert("species1ClusterCount", QString::fromStdString(cluster.species1deStatsCount).toDouble());
		row.insert("species2ClusterCount", QString::fromStdString(cluster.species2deStatsCount).toDouble());
		row.insert("clusterColor", QString::fromStdString(cluster.deStatsColor));
		row.insert("species1Name", _species1Name.getString());
		row.insert("species2Name", _species2Name.getString());
		row.insert("geneName", _geneNameAction.getString());
		chartData.append(row);
	}

	const auto jsonData = QJsonDocument(chartData).toJson(QJsonDocument::Compact).toStdString();
	_plugin.getBarChartWidget().setData(jsonData);
}

SimianViewerPairExpCompOptionsAction::deStatsDataset1SelectionAction::Widget::Widget(QWidget* parent, deStatsDataset1SelectionAction* action) :
	WidgetActionWidget(parent, action)
{
	auto& optionsAction = action->_optionsAction;

	auto dataset1Widget = optionsAction._dataset1Action.createWidget(this);
	dataset1Widget->findChild<QComboBox*>("ComboBox")->setSizeAdjustPolicy(QComboBox::AdjustToContents);

	auto dataset2Widget = optionsAction._dataset2Action.createWidget(this);
	dataset2Widget->findChild<QComboBox*>("ComboBox")->setSizeAdjustPolicy(QComboBox::AdjustToContents);

	auto formLayout = new QFormLayout();
	formLayout->setContentsMargins(0, 0, 0, 0);

	formLayout->addRow(optionsAction._dataset1Action.createLabelWidget(this), dataset1Widget);
	formLayout->addRow(optionsAction._dataset2Action.createLabelWidget(this), dataset2Widget);

	formLayout->addRow(optionsAction._species1Name.createLabelWidget(this), optionsAction._species1Name.createWidget(this));

	formLayout->addRow(optionsAction._species2Name.createLabelWidget(this), optionsAction._species2Name.createWidget(this));

	formLayout->addRow(optionsAction._selectedCrossspeciescluster.createLabelWidget(this), optionsAction._selectedCrossspeciescluster.createWidget(this));

	formLayout->addRow(optionsAction._geneNameAction.createLabelWidget(this), optionsAction._geneNameAction.createWidget(this));

	setLayout(formLayout);
}

SimianViewerPairExpCompOptionsAction::deStatsDataset1SelectionAction::deStatsDataset1SelectionAction(SimianViewerPairExpCompOptionsAction& optionsAction) :
	WidgetAction(nullptr, "deStatsDataset1SelectionAction"),
	_optionsAction(optionsAction)
{
	setText("Options");
	setIcon(mv::util::StyledIcon("database"));

}

void SimianViewerPairExpCompOptionsAction::initLoader()
{
	if (_dataset1Action.getCurrentDataset().isValid() && _dataset2Action.getCurrentDataset().isValid())
	{
		updateData();
	}
}

void SimianViewerPairExpCompOptionsAction::fromVariantMap(const QVariantMap& variantMap)
{
	WidgetAction::fromVariantMap(variantMap);

	_dataset1Action.fromParentVariantMap(variantMap);
	_dataset2Action.fromParentVariantMap(variantMap);
	_geneNameAction.fromParentVariantMap(variantMap);
	_species1Name.fromParentVariantMap(variantMap);
	_species2Name.fromParentVariantMap(variantMap);
	_selectedCrossspeciescluster.fromParentVariantMap(variantMap);
	_selectionColorAction.fromParentVariantMap(variantMap);
	initLoader();
}

QVariantMap SimianViewerPairExpCompOptionsAction::toVariantMap() const
{
	QVariantMap variantMap = WidgetAction::toVariantMap();

	_dataset1Action.insertIntoVariantMap(variantMap);
	_dataset2Action.insertIntoVariantMap(variantMap);
	_geneNameAction.insertIntoVariantMap(variantMap);
	_species1Name.insertIntoVariantMap(variantMap);
	_species2Name.insertIntoVariantMap(variantMap);
	_selectedCrossspeciescluster.insertIntoVariantMap(variantMap);
	_selectionColorAction.insertIntoVariantMap(variantMap);
	return variantMap;
}
