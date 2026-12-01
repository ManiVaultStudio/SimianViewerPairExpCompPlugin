// Chart state shared by rendering and selection handlers.
var _data = null;
var hasReceivedData = false;
var _dataQueue = new SimianViewerPairExpCompDataQueue(1, queueData);
var yAxisLeftTooltip;
var QtBridge;
window.onresize = doALoadOfStuff;
var svg;
var tooltip;
var containerHeight;
var yScaleTooltip;
var pointATooltip;
var pointBTooltip;
var xScaleTooltip;
var species1Name = "";
var species2Name = "";
var selectionColor = "#257afd";
var geneName = "";
var selectedCrossSpeciesCluster = "";
var clusterStorage1 = {};
var clusterStorage2 = {};
const sortingCrossSpeciesClustersList = [
    "Lamp5_1",
    "Lamp5_2",
    "Lamp5_Lhx6_1",
    "Sncg_1",
    "Sncg_2",
    "Sncg_3",
    "Vip_1",
    "Vip_2",
    "Vip_3",
    "Vip_4",
    "Vip_5",
    "Vip_6",
    "Vip_7",
    "Vip_8",
    "Pax6_1",
    "Pax6_2",
    "Sst Chodl_1",
    "Sst_1",
    "Sst_2",
    "Sst_3",
    "Sst_4",
    "Sst_5",
    "Sst_6",
    "Sst_7",
    "Sst_8",
    "Sst_9",
    "Pvalb_1",
    "Pvalb_2",
    "Pvalb_3",
    "Pvalb_4",
    "Chandelier_1",
    "L2/3 IT_1",
    "L2/3 IT_2",
    "L2/3 IT_3",
    "L4 IT_1",
    "L4 IT_2",
    "L5 IT_1",
    "L5 IT_2",
    "L6 IT Car3_1",
    "L6 IT Car3_2",
    "L6 IT_1",
    "Astro_1",
    "Oligo_1",
    "VLMC_1",
    "Endo_1",
    "Micro-PVM_1",
    "OPC_1",
    "OPC_2",
    "L6 CT_1",
    "L6 CT_2",
    "L6b_1",
    "L6b_2",
    "L6b_3",
    "L5 ET_1",
    "L5 ET_2",
    "L5/6 NP_1",
    "L5/6 NP_2"
];
// Connect the embedded page to the Qt WebChannel bridge.
try {
    new QWebChannel(qt.webChannelTransport, function (channel) {
        QtBridge = channel.objects.QtBridge;
        QtBridge.qt_setData.connect(function () { setData(arguments[0]); });
        QtBridge.qt_updateSelectionColor.connect(function () { updateSelectionColor(arguments[0]); });
        QtBridge.qt_setSelectedCrossspeciescluster.connect(function () { setSelectedCrossspeciescluster(arguments[0]); });
        notifyBridgeAvailable();
    });
} catch (error) { isQtAvailable = false; }

function clickMiddleLabel(d) {

    if (selectedCrossSpeciesCluster == d) {
        selectedCrossSpeciesCluster = "";
        if (document.querySelector('#mouseclickSpecies2') && svg) {
            svg.select("#mouseclickSpecies2").remove();
        }
        if (document.querySelector('#mouseclickSpecies1') && svg) {
            svg.select("#mouseclickSpecies1").remove();
        }

        svg
            .call(yAxisLeftTooltip)
            .selectAll("text")
            .style("fill", "black");
        if (isQtAvailable) {
            QtBridge.js_crossspeciesclusterSelection("");
        }
    }
    else {
        selectedCrossSpeciesCluster = d;
        selectBars(selectedCrossSpeciesCluster);
        QtBridge.js_crossspeciesclusterSelection(selectedCrossSpeciesCluster);
    }
}

function clickBar(d) {

    if (selectedCrossSpeciesCluster == d.clusterName) {
        selectedCrossSpeciesCluster = "";
        if (document.querySelector('#mouseclickSpecies2') && svg) {
            svg.select("#mouseclickSpecies2").remove();
        }
        if (document.querySelector('#mouseclickSpecies1') && svg) {
            svg.select("#mouseclickSpecies1").remove();
        }

        svg
            .call(yAxisLeftTooltip)
            .selectAll("text")
            .style("fill", "black");
        if (isQtAvailable) {
            QtBridge.js_crossspeciesclusterSelection("");
        }
    }
    else {
        selectedCrossSpeciesCluster = d.clusterName;
        selectBars(selectedCrossSpeciesCluster);
        QtBridge.js_crossspeciesclusterSelection(selectedCrossSpeciesCluster);
    }
}

function selectBars(d) {
    if (document.querySelector('#mouseclickSpecies2') && svg) {
        svg.select("#mouseclickSpecies2").remove();
    }
    if (document.querySelector('#mouseclickSpecies1') && svg) {
        svg.select("#mouseclickSpecies1").remove();
    }

    svg
        .call(yAxisLeftTooltip)
        .selectAll("text")
        .style("fill", "black");

    svg.append('rect')
        .attr("id", "mouseclickSpecies1")
        .attr('x', pointATooltip - xScaleTooltip(clusterStorage1[d]))
        .attr('y', yScaleTooltip(d))
        .attr('width', xScaleTooltip(clusterStorage1[d]))
        .attr('height', yScaleTooltip.bandwidth())
        .attr('stroke', selectionColor)
        .attr("stroke-width", 2)
        .attr('fill', 'none');


    svg.append('rect')
        .attr("id", "mouseclickSpecies2")
        .attr('x', pointBTooltip)
        .attr('y', yScaleTooltip(d))
        .attr('width', xScaleTooltip(clusterStorage2[d]))
        .attr('height', yScaleTooltip.bandwidth())
        .attr('stroke', selectionColor)
        .attr("stroke-width", 2)
        .attr('fill', 'none');

    svg
        .call(yAxisLeftTooltip)
        .selectAll("text")
        .style("fill", function (m) {
            if (m == d) {
                return selectionColor;
            }
            else {
                return "black";
            }
        });



    if (yScaleTooltip(d) > 1) {
        window.scrollTo(0, yScaleTooltip(d) - 1);
    }
    else {
        window.scrollTo(0, yScaleTooltip(d));
    }
}


function mouseleaveSpecies(d) {
    tooltip
        .style("opacity", 0)
}
function mousemoveSpecies(d) {
    tooltip.style("position", "absolute");

    if (d3.event.pageX > window.innerWidth / 2) {
        tooltip
            .style('left', (d3.event.pageX - 130) + 'px')
    }
    else {
        tooltip
            .style('left', (d3.event.pageX + 130) + 'px')
    }
    var temp;
    if (containerHeight / 2 > window.innerHeight / 2) {
        temp = containerHeight / 2;
    }
    else {
        temp = window.innerHeight / 2;
    }

    if (d3.event.pageY > temp / 2) {
        tooltip
            .style('top', (d3.event.pageY - 10) + 'px')
    }
    else {
        tooltip
            .style('top', (d3.event.pageY + 10) + 'px')
    }

}
function mouseoverSpecies1(d) {
    tooltip
        .html("<div><b>" + d.species1ClusterCount + "</b></div>")
        .style("opacity", 1)
}

function mouseoverSpecies2(d) {
    tooltip
        .html("<div><b>" + d.species2ClusterCount + "</b></div>")
        .style("opacity", 1)
}

// Build the comparison chart from the latest data.
const SimianViewerPairExpCompVis = () => {
    if (!_data || _data.length === 0) {
        d3.select("#my_dataviz").selectAll("*").remove();
        d3.select("#my_dataviz_axes").selectAll("*").remove();
        return;
    }

    d3.select("g").remove();
    d3.select("svg").remove();
    svg = d3.select("#my_dataviz");
    svg.selectAll("*").remove();
    const svgAxes = d3.select("#my_dataviz_axes");
    svgAxes.selectAll("*").remove();

    var barCount = _data.length;

    containerHeight = barCount * 20;
    var marginTooltip = {
        topTooltip: 5,
        rightTooltip: 5,
        bottomTooltip: 1,
        leftTooltip: 5,
        middleTooltip: 80,
    };//middle space
    var wTooltip = (90 / 100) * window.innerWidth;
    var hTooltip =
        containerHeight + marginTooltip.topTooltip + marginTooltip.bottomTooltip;
    var regionWidthTooltip =
        (wTooltip -
            marginTooltip.rightTooltip -
            marginTooltip.leftTooltip -
            marginTooltip.middleTooltip) /
        2;
    pointATooltip = regionWidthTooltip;
    pointBTooltip = wTooltip - regionWidthTooltip;

    svg = d3
        .select("#my_dataviz")
        .append("svg")
        .attr(
            "width",
            marginTooltip.leftTooltip + wTooltip + marginTooltip.rightTooltip
        )
        .attr(
            "height",
            marginTooltip.topTooltip + hTooltip + marginTooltip.bottomTooltip
        )
        .append("g")
        .attr(
            "transform",
            translation(marginTooltip.leftTooltip, marginTooltip.topTooltip)
        );

    tooltip = d3.select("#my_dataviz")
        .append("div")
        .style("opacity", 0)
        .attr("class", "tooltip")
        .style("background-color", "white")
        .style("border", "solid")
        .style("border-width", "1px")
        .style("border-radius", "5px");
    var maxValueTooltip = Math.max(
        d3.max(_data, function (d) {
            return d.species1ClusterCount;
        }),
        d3.max(_data, function (d) {
            return d.species2ClusterCount;
        })
    );
    xScaleTooltip = d3
        .scaleLinear()
        .domain([0, maxValueTooltip])
        .range([0, regionWidthTooltip])
        .nice();
    yScaleTooltip = d3
        .scaleBand()
        .domain(
            _data.map(function (d) {
                return d.clusterName;
            })
        )
        .rangeRound([hTooltip, 0])
        .padding(0.1);
    yAxisLeftTooltip = d3
        .axisRight()
        .scale(yScaleTooltip)
        .tickSize(4, 0)
        .tickPadding(marginTooltip.middleTooltip - 40);///middlespace
    var yAxisRightTooltip = d3
        .axisLeft()
        .scale(yScaleTooltip)
        .tickSize(4, 0)
        .tickFormat("");

    var leftBarGroupTooltip = svg
        .append("g")
        .attr("transform", translation(pointATooltip, 0) + "scale(-1,1)");
    var rightBarGroupTooltip = svg
        .append("g")
        .attr("transform", translation(pointBTooltip, 0));
    svg
        .append("g")
        .attr("class", "axis y left")
        .attr("transform", translation(pointATooltip, 0))
        .call(yAxisLeftTooltip)
        .selectAll("text")
        .on("click", clickMiddleLabel)
        .attr("shape-rendering", "crispEdges")
        .style("cursor", "pointer")
        .attr("fill", "black")
        .attr("font-size", "10").style("font-family", "Arial")
        .style("text-anchor", "middle");
    svg
        .append("g")
        .attr("class", "axis y right")
        .attr("transform", translation(pointBTooltip, 0))
        .attr("shape-rendering", "crispEdges")
        .attr("fill", "black")
        .attr("font-size", "10").style("font-family", "Arial")
        .call(yAxisRightTooltip);

    leftBarGroupTooltip
        .selectAll(".bar.left")
        .data(_data)
        .enter()
        .append("rect")
        .attr("class", "bar left")
        .attr("x", 0)
        .attr("y", function (d) {
            return yScaleTooltip(d.clusterName);
        })
        .attr("width", function (d) {
            return xScaleTooltip(d.species1ClusterCount);
        })
        .attr("fill", function (d) {
            return d.clusterColor;
        })
        .attr("height", yScaleTooltip.bandwidth())
        .on("click", clickBar)
        .style("cursor", "pointer")
        .on("mouseover", mouseoverSpecies1)
        .on("mousemove", mousemoveSpecies)
        .on("mouseleave", mouseleaveSpecies)
        ;
    rightBarGroupTooltip
        .selectAll(".bar.right")
        .data(_data)
        .enter()
        .append("rect")
        .attr("class", "bar right")
        .attr("x", 0)
        .attr("y", function (d) {
            return yScaleTooltip(d.clusterName);
        })
        .attr("width", function (d) {
            return xScaleTooltip(d.species2ClusterCount);
        })
        .attr("fill", function (d) {
            return d.clusterColor;
        })
        .attr("height", yScaleTooltip.bandwidth())
        .style("cursor", "pointer")
        .on("click", clickBar)
        .on("mouseover", mouseoverSpecies2)
        .on("mousemove", mousemoveSpecies)
        .on("mouseleave", mouseleaveSpecies)
        ;
    function translation(x, y) {
        return "translate(" + x + "," + y + ")";
    }

    var svgAxis = svgAxes
        .append("svg")
        .attr(
            "width",
            marginTooltip.leftTooltip + wTooltip + marginTooltip.rightTooltip
        )
        .attr("height", 40)
        .append("g")
        .attr(
            "transform",
            translation(marginTooltip.leftTooltip, marginTooltip.topTooltip)
        );
    var xAxisRightTooltip = d3.axisTop().scale(xScaleTooltip).ticks(2);
    var xAxisLeftTooltip = d3
        .axisTop()
        .scale(xScaleTooltip.copy().range([pointATooltip, 0 + 5]))
        .ticks(2);//tick
    svgAxis
        .append("g")
        .attr("class", "axis x left")
        .attr("transform", translationAxes(0, 12))
        .attr("shape-rendering", "crispEdges")
        .attr("fill", "black")
        .call(xAxisLeftTooltip)
        .selectAll("text")
        .attr("dy", ".21em");
    svgAxis
        .append("g")
        .attr("class", "axis x right")
        .attr("transform", translationAxes(pointBTooltip, 12))
        .attr("shape-rendering", "crispEdges")
        .attr("fill", "black")
        .call(xAxisRightTooltip)
        .selectAll("text")
        .attr("dy", ".21em");

    svgAxis
        .append("text")
        .attr("text-anchor", "middle")
        .attr("x", pointATooltip / 2)
        .attr("y", 26)
        .text(species1Name)
        .attr("font-size", "10").style("font-family", "Arial");

    svgAxis
        .append("text")
        .attr("text-anchor", "middle")
        .attr("x", pointBTooltip / 2 + pointBTooltip)
        .attr("y", 26)
        .text(species2Name)
        .attr("font-size", "10").style("font-family", "Arial");

    svgAxis
        .append("text")
        .attr("text-anchor", "middle")
        .attr("x", pointATooltip + (pointBTooltip - pointATooltip) / 2)
        .attr("y", 27)
        .text(geneName)
        .attr("font-size", "10").style("font-family", "Arial");
    svgAxis
        .append("text")
        .attr("text-anchor", "middle")
        .attr("x", pointATooltip + (pointBTooltip - pointATooltip) / 2)
        .attr("y", 15)
        .text("Gene")
        .attr("font-size", "10").style("font-family", "Arial");

    svgAxis.selectAll(".tick").each(function (d) {
        if (d === 0.0 || d === 0) {
            this.remove();
        }
    });
    function translationAxes(x, y) {
        return "translate(" + x + "," + y + ")";
    }
    if (selectedCrossSpeciesCluster !== "") {
        selectBars(selectedCrossSpeciesCluster);
    }

};


// Accept the serialized chart data and pass it through the single-item queue.
function setData(d) {
    _dataQueue.addData(d);
}

function setSelectedCrossspeciescluster(d) {
    if (d !== "") {
        selectedCrossSpeciesCluster = d;
        if (!_data || _data.length === 0 || !svg || !yScaleTooltip || !xScaleTooltip) {
            return;
        }
        selectBars(selectedCrossSpeciesCluster);
    }
    else {
        selectedCrossSpeciesCluster = "";
        if (!_data || _data.length === 0 || !svg || !yAxisLeftTooltip) {
            return;
        }
        if (document.querySelector('#mouseclickSpecies2') && svg) {
            svg.select("#mouseclickSpecies2").remove();
        }
        if (document.querySelector('#mouseclickSpecies1') && svg) {
            svg.select("#mouseclickSpecies1").remove();
        }


        svg
            .call(yAxisLeftTooltip)
            .selectAll("text")
            .style("fill", "black");
    }
}

function queueData(d) {
    _data = JSON.parse(d);
    clusterStorage1 = {};
    clusterStorage2 = {};

    if (_data.length === 0) {
        species1Name = "";
        species2Name = "";
        geneName = "";
        hasReceivedData = true;
        SimianViewerPairExpCompVis();
        return;
    }

    for (var i = 0; i < _data.length; i++) {
        clusterStorage1[_data[i].clusterName] = _data[i].species1ClusterCount;
        clusterStorage2[_data[i].clusterName] = _data[i].species2ClusterCount;
    }

    _data.sort(function (a, b) {
        return sortingCrossSpeciesClustersList.indexOf(b.clusterName) - sortingCrossSpeciesClustersList.indexOf(a.clusterName)
    });

    species1Name = _data[0].species1Name;
    species2Name = _data[0].species2Name;
    geneName = _data[0].geneName;
    SimianViewerPairExpCompVis();
    hasReceivedData = true;
}

function updateSelectionColor(d) {
    var regex = /^#([A-Fa-f0-9]{6}|[A-Fa-f0-9]{3})$/;
    if (regex.test(d)) {
        selectionColor = d;
        SimianViewerPairExpCompVis();
    }

}

// Redraw only after the chart has received its first data payload.
function doALoadOfStuff() {
    if (hasReceivedData) { SimianViewerPairExpCompVis(); }
}




document.addEventListener("DOMContentLoaded", function (event) {
    if (hasReceivedData) { SimianViewerPairExpCompVis(); }
});
