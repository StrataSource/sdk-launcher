#pragma once

#include <QMainWindow>

class QAction;
class QMenu;
class QScrollArea;

class Window : public QMainWindow {
	Q_OBJECT;

public:
	explicit Window(QWidget* parent = nullptr);

	[[nodiscard]] static QString getStrataIconPath();

	[[nodiscard]] static QString getSDKLauncherIconPath();

	void loadMostRecentGameConfig();

	void loadDefaultGameConfig();

	void loadGameConfig(const QString& path);

	void regenerateRecentConfigs();

private:
	QString gameDefault;
	bool configUsingLegacyBinDir;
	QMap<QString, QString> configModTemplateURL;

	QMenu* recent;
	QAction* config_loadDefault;
	QAction* game_overrideGame;
	QAction* game_resetToDefault;
	QMenu* utilities_createNewMod;
	QAction* utilities_createNewAddon;

	QScrollArea* scrollArea;
};
