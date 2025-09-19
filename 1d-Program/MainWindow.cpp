#include "MainWindow.h"
#include "ui_MainWindow.h"

MainWindow::MainWindow(QWidget *parent)
	: QMainWindow(parent)
	, ui(new Ui::MainWindow)
{
	ui->setupUi(this);

	ui->originalChart->setChart(m_originalChart.get());
	m_originalChart->addSeries(m_originalSeries.get());
	m_originalChart->setAnimationOptions(QChart::SeriesAnimations);
	m_originalChart->legend()->hide();
	m_originalChart->createDefaultAxes();
	m_originalChart->axisX()->setRange(m_startX, m_endX);
	m_originalChart->axisY()->setRange(m_startY, m_endY);

	ui->simpleTransformChart->setChart(m_simpleTransformChart.get());
	m_simpleTransformChart->setAnimationOptions(QChart::SeriesAnimations);
	m_simpleTransformChart->addSeries(new QLineSeries(m_simpleTransformChart.get()));
	m_simpleTransformChart->legend()->hide();
	m_simpleTransformChart->createDefaultAxes();
	m_simpleTransformChart->axisX()->setRange(m_startX, m_endX);
	m_simpleTransformChart->axisY()->setRange(m_startY, m_endY);

	ui->waveletTransformChart->setChart(m_waveletTransformChart.get());
	m_waveletTransformChart->setAnimationOptions(QChart::SeriesAnimations);
	m_waveletTransformChart->addSeries(new QLineSeries(m_waveletTransformChart.get()));
	m_waveletTransformChart->legend()->hide();
	m_waveletTransformChart->createDefaultAxes();
	m_waveletTransformChart->axisX()->setRange(m_startX, m_endX);
	m_waveletTransformChart->axisY()->setRange(m_startY, m_endY);

	connect(ui->drawChartsButton, &QPushButton::clicked, this, &MainWindow::drawCharts);
	connect(ui->clearCoefButton, &QPushButton::clicked, this, &MainWindow::clearCoef);
}

void MainWindow::drawOriginalChart()
{
	m_originalSeries->clear();
	for (int i = 0; i <= m_originalChartPointsCount; i++)
	{
		double x = m_startX + (m_endX - m_startX) * i / m_originalChartPointsCount;
		double y = function2(x);
		m_originalSeries->append(x, y);
	}
	m_originalChart->createDefaultAxes();
	m_originalChart->axisX()->setRange(m_startX, m_endX);
	m_originalChart->axisY()->setRange(m_startY, m_endY);
}

double MainWindow::function1(double x)
{
	if (x >=0 && x < 0.25)
		return 9;
	if (x >= 0.25 && x < 0.5)
		return 7;
	if (x >= 0.5 && x < 0.75)
		return 3;
	if (x >= 0.75 && x <= 1)
		return 5;
	return 0;
}

void MainWindow::drawSimpleTransformChart()
{
	m_originalChartSegmentsY.clear();
	m_simpleTransformChart->removeAllSeries();
	for (int i = 0; i < m_segmentsCount; i++)
	{
		double x = m_startX + (m_endX - m_startX) * i / m_segmentsCount;
		double y = function2(x);
		m_originalChartSegmentsY.append(y);
		if (!m_clearedTransformCoefs[i])
		{
			QLineSeries* currentSeries = new QLineSeries();
			currentSeries->append(x, y);
			x = m_startX + (m_endX - m_startX) * (i + 1) / m_segmentsCount;
			currentSeries->append(x, y);
			currentSeries->setPen(m_originalSeries->pen());
			m_simpleTransformChart->addSeries(currentSeries);
		}
	}
	m_simpleTransformChart->createDefaultAxes();
	m_simpleTransformChart->axisX()->setRange(m_startX, m_endX);
	m_simpleTransformChart->axisY()->setRange(m_startY, m_endY);
}

void MainWindow::drawWaveletTransformChart()
{
	m_waveletTransformChart->removeAllSeries();
	bool allCoefsCleared{true};
	for (int i = 0; i < m_segmentsCount; i++)
		allCoefsCleared = allCoefsCleared && m_clearedTransformCoefs[i];
	if (allCoefsCleared)
		return;
	buildWaveletCoefficients();
	QVector<double> points(m_segmentsCount, m_waveletTransformCoefs[0]);
	int coefIndex{1};
	int pow2{1};
	while (coefIndex < points.size())
	{
		for (int i = 1; i <= pow2; i++)
		{
			int startPow2PointsIndex{(i - 1) * points.size() / pow2};
			int endPow2PointsIndex{i * points.size() / pow2};
			int middlePow2PointsIndex{(startPow2PointsIndex + endPow2PointsIndex) / 2};
			if (!m_clearedTransformCoefs[coefIndex])
			{
				for (int j = startPow2PointsIndex; j < middlePow2PointsIndex; j++)
					points[j] += m_waveletTransformCoefs[coefIndex];
				for (int j = middlePow2PointsIndex; j < endPow2PointsIndex; j++)
					points[j] -= m_waveletTransformCoefs[coefIndex];
			}
			coefIndex++;
		}
		pow2 *= 2;
	}
	m_waveletTransformChart->removeAllSeries();
	for (int i = 0; i < m_segmentsCount; i++)
	{
		QLineSeries* currentSeries = new QLineSeries();
		double x = m_startX + (m_endX - m_startX) * i / m_segmentsCount;
		double y = points[i];
		currentSeries->append(x, y);
		x = m_startX + (m_endX - m_startX) * (i + 1) / m_segmentsCount;
		currentSeries->append(x, y);
		currentSeries->setPen(m_originalSeries->pen());
		m_waveletTransformChart->addSeries(currentSeries);
	}
	m_waveletTransformChart->createDefaultAxes();
	m_waveletTransformChart->axisX()->setRange(m_startX, m_endX);
	m_waveletTransformChart->axisY()->setRange(m_startY, m_endY);
}

void MainWindow::buildWaveletCoefficients()
{
	QVector<double> a = m_originalChartSegmentsY;
	QVector<double> b;
	while (a.size() > 1)
	{
		QVector<double> c;
		for (int i = 0; i < a.size() - 1; i += 2)
			c.append((a[i] - a[i + 1]) / 2);
		std::reverse(c.begin(), c.end());
		for (auto elem : c)
			b.append(elem);
		c.clear();
		for (int i = 0; i < a.size(); i += 2)
			c.push_back((a[i] + a[i + 1]) / 2);
		a = c;
	}
	b.push_back(a[0]);
	std::reverse(b.begin(), b.end());
	m_waveletTransformCoefs = b;
}

void MainWindow::clearCoef()
{
	int clearedCoefIndex = ui->clearCoefNumberSpinBox->value();
	if (clearedCoefIndex < m_clearedTransformCoefs.size())
		m_clearedTransformCoefs[clearedCoefIndex] = true;
	drawSimpleTransformChart();
	drawWaveletTransformChart();
}

void MainWindow::drawCharts()
{
	m_segmentsCount = pow(2, ui->partitionsPowSpinBox->value());
	m_clearedTransformCoefs = QVector<bool>(m_segmentsCount, false);
	drawOriginalChart();
	drawSimpleTransformChart();
	drawWaveletTransformChart();
}

MainWindow::~MainWindow()
{
	delete ui;
}
