#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtCharts>
#include <memory>
#include <math.h>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
	Q_OBJECT

public:
	MainWindow(QWidget *parent = nullptr);
	void drawOriginalChart();
	void drawCharts();
	void drawSimpleTransformChart();
	void drawWaveletTransformChart();
	void buildWaveletCoefficients();
	void clearCoef();
	double function1(double x);
	double function2(double x);
	~MainWindow();

private:
	Ui::MainWindow *ui;
	int m_segmentsCount;
	std::unique_ptr<QChart> m_originalChart{std::make_unique<QChart>()};
	std::unique_ptr<QLineSeries> m_originalSeries{std::make_unique<QLineSeries>()};
	std::unique_ptr<QChart> m_simpleTransformChart{std::make_unique<QChart>()};
	std::unique_ptr<QChart> m_waveletTransformChart{std::make_unique<QChart>()};
	QVector<double> m_originalChartSegmentsY;
	QVector<double> m_waveletTransformCoefs;
	QVector<bool> m_clearedTransformCoefs;
	const int m_originalChartPointsCount{10000};
	const double m_startX{-M_PI};
	const double m_endX{M_PI};
	const double m_startY{-1.1};
	const double m_endY{1.1};
};

inline double MainWindow::function2(double x)
{
	return sin(10 * x);
}

#endif // MAINWINDOW_H
