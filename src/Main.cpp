#include <QApplication>
#include <QCheckBox>
#include <QMenu>
#include <QPainter>
#include <QProxyStyle>
#include <QStyleHints>
#include <QStyleOption>

#include "Config.h"
#include "Window.h"

namespace {

class LauncherStyle : public QProxyStyle {
public:
	using QProxyStyle::QProxyStyle;

	int pixelMetric(PixelMetric metric, const QStyleOption* option, const QWidget* widget) const override {
		const int size = QProxyStyle::pixelMetric(metric, option, widget);
		if (metric == PM_SmallIconSize && qobject_cast<const QMenu*>(widget)) {
			// Match the launch buttons' 16x16 icons when Fusion scales menu icons down.
			return qMax(size, 16);
		}
		if ((metric == PM_IndicatorWidth || metric == PM_IndicatorHeight) && qobject_cast<const QCheckBox*>(widget)) {
			// Keep checkbox indicators readable when Fusion scales them down.
			return qMax(size, 16);
		}
		return size;
	}

	void drawPrimitive(PrimitiveElement element, const QStyleOption* option, QPainter* painter, const QWidget* widget) const override {
		QProxyStyle::drawPrimitive(element, option, painter, widget);
		if (element != PE_IndicatorCheckBox || !qobject_cast<const QCheckBox*>(widget) || option->palette.base().color().lightness() >= 128) {
			return;
		}

		// Keep the native check mark and outline the box against dark backgrounds.
		auto outline = option->palette.text().color();
		outline.setAlphaF(0.65f);
		painter->save();
		painter->setPen(outline);
		painter->setBrush(Qt::NoBrush);
		painter->drawRect(QRectF{option->rect}.adjusted(0.5, 0.5, -0.5, -0.5));
		painter->restore();
	}

	QSize sizeFromContents(ContentsType type, const QStyleOption* option, const QSize& contentsSize, const QWidget* widget) const override {
		auto size = QProxyStyle::sizeFromContents(type, option, contentsSize, widget);
		if (type == CT_MenuItem) {
			// Fusion can paint a wider icon column than it measures at low DPI.
			// Reserve a square on each side of the label for icons, arrows and margins.
			size.setWidth(qMax(size.width(), contentsSize.width() + 2 * size.height()));
		}
		return size;
	}
};

} // namespace

int main(int argc, char** argv) {
	QCoreApplication::setOrganizationName(PROJECT_ORGANIZATION.data());
	QCoreApplication::setApplicationName(PROJECT_NAME.data());
	QCoreApplication::setApplicationVersion(PROJECT_VERSION.data());

#if !defined(__APPLE__) && !defined(_WIN32)
	QGuiApplication::setDesktopFileName(PROJECT_NAME.data());
#endif

	QApplication app(argc, argv);

	if (QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark || QApplication::style()->name() == "fusion") {
		QApplication::setStyle(new LauncherStyle("fusion"));
	}

	auto* window = new Window;
	window->show();

	return QApplication::exec();
}
