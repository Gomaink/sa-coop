#include <QIcon>
#include "MenuIdentity.h"
#include <QSizePolicy>
#include "NativeServerPanel.h"
#include <QTabWidget>
#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QLocale>
#include <QLibraryInfo>
#include <QTranslator>
#include "Theme.h"
#include <QCloseEvent>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QGroupBox>
#include <QInputDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QProcess>
#include <QProcessEnvironment>
#include <QPushButton>
#include <QSettings>
#include <QVBoxLayout>
#include <QWidget>

class Launcher final : public QWidget
{
public:
    explicit Launcher(const QString &toolsDirectory)
        : tools(QDir(toolsDirectory).absolutePath())
    {
        setWindowTitle(QCoreApplication::translate("LauncherText", "SA:COOP — Linux Launcher"));
        resize(920, 740);

        auto *layout = new QVBoxLayout(this);
        layout->setContentsMargins(22, 18, 22, 18);
        layout->setSpacing(10);

        auto *heading = new QLabel("SA:COOP");
        heading->setObjectName("brandTitle");

        layout->addWidget(heading);
        auto *subtitle = new QLabel(
            QCoreApplication::translate("LauncherText", "Linux Launcher · v0.8.0 dev")
        );
        subtitle->setObjectName("brandSubtitle");


        auto *languageRow = new QHBoxLayout;
        auto *languageLabel = new QLabel(QCoreApplication::translate("LauncherText", "Language"));
        auto *language = new QComboBox;

        language->addItem(QCoreApplication::translate("LauncherText", "System default"), "system");
        language->addItem("Русский", "ru_RU");
        language->addItem("English", "en");
        language->addItem("Português (Brasil)", "pt_BR");

        const int selected = language->findData(
            settings.value("ui/language", "system")
        );

        language->setCurrentIndex(qMax(0, selected));

        languageRow->addWidget(subtitle);
        languageRow->addStretch();
        languageRow->addWidget(languageLabel);
        languageRow->addWidget(language);

        layout->addLayout(languageRow);

        connect(language, &QComboBox::currentIndexChanged,
            this, [this, language](int index) {
                settings.setValue(
                    "ui/language", language->itemData(index)
                );
                settings.sync();

                QMessageBox::information(
                    this,
                    QCoreApplication::translate("LauncherText", "Language changed"),
                    QCoreApplication::translate("LauncherText", "Restart the launcher to apply the new language.")
                );
            });


        auto *tabs = new QTabWidget;
        auto *gamePage = new QWidget;
        auto *gameLayout = new QVBoxLayout(gamePage);
        gameLayout->setContentsMargins(16, 16, 16, 16);
        gameLayout->setSpacing(12);

        serverPanel = new NativeServerPanel(settings);

        tabs->addTab(gamePage, QCoreApplication::translate("LauncherText", "Game"));
        tabs->addTab(serverPanel, QCoreApplication::translate("LauncherText", "Native Server"));

        layout->addWidget(tabs, 1);

        controls = new QWidget;
        auto *controlLayout = new QVBoxLayout(controls);
        controlLayout->setContentsMargins(0, 0, 0, 0);
        controlLayout->setSpacing(16);
        controls->setSizePolicy(
            QSizePolicy::Preferred, QSizePolicy::Fixed
        );

        auto *configuration = new QWidget;
        auto *configurationSection = new QVBoxLayout(configuration);
        configurationSection->setContentsMargins(0, 0, 0, 0);
        configurationSection->setSpacing(12);

        auto *configurationTitle = new QLabel(QCoreApplication::translate("LauncherText", "Configuration"));
        configurationTitle->setStyleSheet(
            "color: #ACCBF1; font-weight: 600; font-size: 14px;"
        );

        configurationSection->addWidget(configurationTitle);
        auto *form = new QFormLayout;
        form->setContentsMargins(0, 0, 0, 0);
        form->setVerticalSpacing(12);
        form->setHorizontalSpacing(16);
        form->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
        configurationSection->addLayout(form);

        game = addDirectoryField(
            form,
            QCoreApplication::translate("LauncherText", "Game directory"),
            settings.value("game").toString()
        );

        prefix = addDirectoryField(
            form,
            QCoreApplication::translate("LauncherText", "Wine prefix"),
            settings.value("prefix").toString()
        );


        controlLayout->addWidget(configuration);

        auto *syncLanguage = new QCheckBox(
            QCoreApplication::translate(
                "LauncherText",
                "Use launcher language in the game"
            )
        );

        syncLanguage->setChecked(
            settings.value("game/syncLanguage", false).toBool()
        );

        controlLayout->addWidget(syncLanguage);

        connect(syncLanguage, &QCheckBox::toggled,
            this, [this](bool enabled) {
                settings.setValue("game/syncLanguage", enabled);
                settings.sync();
            });

        auto *actions = new QHBoxLayout;

        auto *diagnose = new QPushButton(QCoreApplication::translate("LauncherText", "Diagnostics"));
        auto *verify = new QPushButton(QCoreApplication::translate("LauncherText", "Verify installation"));

        actions->addWidget(diagnose);
        actions->addWidget(verify);

        controlLayout->addLayout(actions);

        auto *management = new QWidget;
        auto *managementSection = new QVBoxLayout(management);
        managementSection->setContentsMargins(0, 0, 0, 0);
        managementSection->setSpacing(12);

        auto *managementTitle = new QLabel(QCoreApplication::translate("LauncherText", "Mod management"));
        managementTitle->setStyleSheet(
            "color: #ACCBF1; font-weight: 600; font-size: 14px;"
        );

        managementSection->addWidget(managementTitle);
        auto *managementLayout = new QHBoxLayout;
        managementLayout->setContentsMargins(0, 0, 0, 0);
        managementLayout->setSpacing(10);
        managementSection->addLayout(managementLayout);

        auto *installButton = new QPushButton(QCoreApplication::translate("LauncherText", "Install"));
        auto *updateButton = new QPushButton(QCoreApplication::translate("LauncherText", "Update"));
        auto *uninstallButton = new QPushButton(QCoreApplication::translate("LauncherText", "Uninstall"));
        auto *restoreButton = new QPushButton(QCoreApplication::translate("LauncherText", "Restore"));

        managementLayout->addWidget(installButton);
        managementLayout->addWidget(updateButton);
        managementLayout->addWidget(uninstallButton);
        managementLayout->addWidget(restoreButton);

        controlLayout->addWidget(management);

        connect(
            installButton,
            &QPushButton::clicked,
            this,
            [this] { manageArchive(false); }
        );

        connect(
            updateButton,
            &QPushButton::clicked,
            this,
            [this] { manageArchive(true); }
        );

        connect(
            uninstallButton,
            &QPushButton::clicked,
            this,
            [this] {
                if (!validatePaths(false))
                    return;

                maintenance(
                    QCoreApplication::translate("LauncherText", "Uninstall SA:COOP"),
                    QCoreApplication::translate("LauncherText", "The mod and its player data will be moved "
                    "into a local backup. GTA files are preserved."),
                    {
                        script("uninstall.py"),
                        "--game", game->text()
                    }
                );
            }
        );

        connect(
            restoreButton,
            &QPushButton::clicked,
            this,
            [this] { restoreBackup(); }
        );

        auto *play = new QPushButton(QCoreApplication::translate("LauncherText", "Launch game"));
        play->setMinimumHeight(48);
        play->setObjectName("primaryAction");

        controlLayout->addWidget(play);
        gameLayout->addWidget(controls);

        status = new QLabel(QCoreApplication::translate("LauncherText", "Ready"));
        gameLayout->addWidget(status);

        output = new QPlainTextEdit;
        output->setReadOnly(true);
        output->setMinimumHeight(140);
        output->setMaximumBlockCount(5000);
        output->setPlaceholderText(
            QCoreApplication::translate("LauncherText", "Diagnostics and game output will appear here.")
        );

        gameLayout->addWidget(output, 1);

        process.setProcessChannelMode(
            QProcess::MergedChannels
        );

        connect(
            &process,
            &QProcess::readyReadStandardOutput,
            this,
            [this] {
                output->moveCursor(QTextCursor::End);

                output->insertPlainText(
                    QString::fromLocal8Bit(
                        process.readAllStandardOutput()
                    )
                );

                output->moveCursor(QTextCursor::End);
            }
        );

        connect(
            &process,
            &QProcess::finished,
            this,
            [this](int code, QProcess::ExitStatus result) {
                controls->setEnabled(true);

                if (result == QProcess::CrashExit) {
                    status->setText(QCoreApplication::translate("LauncherText", "Process crashed"));
                } else {
                    status->setText(
                        QString(QCoreApplication::translate("LauncherText", "Process finished — exit code %1"))
                            .arg(code)
                    );
                }
            }
        );

        connect(
            &process,
            &QProcess::errorOccurred,
            this,
            [this](QProcess::ProcessError error) {
                if (error == QProcess::FailedToStart) {
                    controls->setEnabled(true);
                    status->setText(QCoreApplication::translate("LauncherText", "Failed to start process"));
                    output->appendPlainText(
                        process.errorString()
                    );
                }
            }
        );

        connect(
            diagnose,
            &QPushButton::clicked,
            this,
            [this] {
                if (!validatePaths(false))
                    return;

                QStringList arguments{
                    script("doctor.py"),
                    "--game", game->text(),
                    "--installed"
                };

                if (!prefix->text().isEmpty()) {
                    arguments << "--prefix" << prefix->text();
                }

                execute("python3", arguments);
            }
        );

        connect(
            verify,
            &QPushButton::clicked,
            this,
            [this] {
                if (!validatePaths(false))
                    return;

                execute("python3", {
                    script("verify.py"),
                    "--game", game->text()
                });
            }
        );

        connect(
            play,
            &QPushButton::clicked,
            this,
            [this] {
                if (!validatePaths(true))
                    return;

                QStringList arguments{
                    script("run.sh"),
                    game->text(),
                    prefix->text()
                };

                if (settings.value(
                    "game/syncLanguage", false
                ).toBool()) {
                    arguments << QCoreApplication::instance()
                        ->property("saGameLanguage").toString();
                }

                execute("bash", arguments);
            }
        );
    }

protected:
    void closeEvent(QCloseEvent *event) override
    {
        if (serverPanel->running()) {
            QMessageBox::information(
                this,
                QCoreApplication::translate("LauncherText", "Native server running"),
                QCoreApplication::translate("LauncherText", "Stop the native server before closing the launcher.")
            );

            event->ignore();
            return;
        }

        serverPanel->saveSettings();

        if (process.state() != QProcess::NotRunning) {
            QMessageBox::information(
                this,
                QCoreApplication::translate("LauncherText", "Process running"),
                QCoreApplication::translate("LauncherText", "Close the game or wait for the operation to finish.")
            );

            event->ignore();
            return;
        }

        saveSettings();
        event->accept();
    }

private:
    QString tools;

    QSettings settings;
    NativeServerPanel *serverPanel = nullptr;
    QProcess process;

    QWidget *controls = nullptr;
    QLineEdit *game = nullptr;
    QLineEdit *prefix = nullptr;
    QLabel *status = nullptr;
    QPlainTextEdit *output = nullptr;

    QString script(const QString &name) const
    {
        return QDir(tools).filePath(name);
    }

    QLineEdit *addDirectoryField(
        QFormLayout *form,
        const QString &label,
        const QString &initial
    )
    {
        auto *field = new QLineEdit(initial);
        auto *browse = new QPushButton(QCoreApplication::translate("LauncherText", "Browse"));

        field->setMinimumHeight(36);
        browse->setMinimumHeight(36);
        browse->setMinimumWidth(100);

        auto *row = new QHBoxLayout;
        row->setContentsMargins(0, 0, 0, 0);
        row->setSpacing(10);

        row->addWidget(field, 1);
        row->addWidget(browse);

        form->addRow(label, row);

        connect(
            browse,
            &QPushButton::clicked,
            this,
            [this, field] {
                QString selected =
                    QFileDialog::getExistingDirectory(
                        this,
                        QCoreApplication::translate("LauncherText", "Select directory"),
                        field->text().isEmpty()
                            ? QDir::homePath()
                            : field->text()
                    );

                if (!selected.isEmpty())
                    field->setText(selected);
            }
        );

        return field;
    }

    void maintenance(
        const QString &title,
        const QString &description,
        QStringList arguments
    )
    {
        QMessageBox dialog(this);

        dialog.setWindowTitle(title);
        dialog.setIcon(QMessageBox::Question);
        dialog.setText(description);
        dialog.setInformativeText(
            QCoreApplication::translate("LauncherText", "Close GTA and its multiplayer server before continuing.")
        );

        auto *preview = dialog.addButton(
            QCoreApplication::translate("LauncherText", "Preview"),
            QMessageBox::ActionRole
        );

        auto *apply = dialog.addButton(
            QCoreApplication::translate("LauncherText", "Apply"),
            QMessageBox::AcceptRole
        );

        auto *cancel = dialog.addButton(QMessageBox::Cancel);

        dialog.setDefaultButton(cancel);
        dialog.exec();

        if (dialog.clickedButton() == apply) {
            auto answer = QMessageBox::warning(
                this,
                QCoreApplication::translate("LauncherText", "Confirm operation"),
                QCoreApplication::translate("LauncherText", "Apply this operation to the selected game directory?"),
                QMessageBox::Yes | QMessageBox::No,
                QMessageBox::No
            );

            if (answer != QMessageBox::Yes)
                return;

            arguments << "--apply";
        } else if (dialog.clickedButton() != preview) {
            return;
        }

        arguments.prepend("-u");

        execute("python3", arguments);
    }

    void manageArchive(bool updating)
    {
        if (!validatePaths(false))
            return;

        const QString archive = QFileDialog::getOpenFileName(
            this,
            QCoreApplication::translate("LauncherText", "Select SA:COOP release archive"),
            settings.value(
                "archiveDirectory",
                QDir::homePath()
            ).toString(),
            QCoreApplication::translate("LauncherText", "ZIP archives (*.zip)")
        );

        if (archive.isEmpty())
            return;

        settings.setValue(
            "archiveDirectory",
            QFileInfo(archive).absolutePath()
        );

        QStringList arguments{
            script(updating ? "update.py" : "install.py"),
            "--game", game->text(),
            "--archive", archive
        };

        if (!updating) {
            const auto answer = QMessageBox::question(
                this,
                QCoreApplication::translate("LauncherText", "Existing ASI loader"),
                QCoreApplication::translate("LauncherText", "Does this GTA installation already have "
                "a working ASI loader?"),
                QMessageBox::Yes | QMessageBox::No,
                QMessageBox::No
            );

            if (answer != QMessageBox::Yes)
                return;

            arguments << "--existing-loader";
        }

        maintenance(
            updating ? QCoreApplication::translate("LauncherText", "Update SA:COOP") : QCoreApplication::translate("LauncherText", "Install SA:COOP"),
            updating
                ? QCoreApplication::translate("LauncherText", "Update the managed installation and create a backup.")
                : QCoreApplication::translate("LauncherText", "Install SA:COOP while preserving the existing ASI loader."),
            arguments
        );
    }

    void restoreBackup()
    {
        if (!validatePaths(false))
            return;

        const QDir backups(
            QDir(game->text()).filePath(".sa-coop-backups")
        );

        if (QFileInfo(backups.absolutePath()).isSymLink()) {
            QMessageBox::warning(
                this,
                QCoreApplication::translate("LauncherText", "Backups"),
                QCoreApplication::translate("LauncherText", "Unsafe backup directory.")
            );
            return;
        }

        QStringList validBackups;

        const auto entries = backups.entryInfoList(
            QStringList{"backup-*"},
            QDir::Dirs | QDir::NoDotAndDotDot | QDir::NoSymLinks,
            QDir::Time
        );

        for (const auto &entry : entries) {
            const QDir backup(entry.absoluteFilePath());

            const QFileInfo plugin(
                backup.filePath("coop.asi")
            );

            const QFileInfo directory(
                backup.filePath("coop")
            );

            const QFileInfo manifest(
                backup.filePath("coop/.sa-coop-linux.json")
            );

            if (
                plugin.isFile() && !plugin.isSymLink()
                && directory.isDir() && !directory.isSymLink()
                && manifest.isFile() && !manifest.isSymLink()
            ) {
                validBackups << entry.fileName();
            }
        }

        if (validBackups.isEmpty()) {
            QMessageBox::information(
                this,
                QCoreApplication::translate("LauncherText", "Backups"),
                QCoreApplication::translate("LauncherText", "No restorable backups found.")
            );
            return;
        }

        bool accepted = false;

        const QString selected = QInputDialog::getItem(
            this,
            QCoreApplication::translate("LauncherText", "Restore backup"),
            QCoreApplication::translate("LauncherText", "Select a backup:"),
            validBackups,
            0,
            false,
            &accepted
        );

        if (!accepted || selected.isEmpty())
            return;

        maintenance(
            QCoreApplication::translate("LauncherText", "Restore SA:COOP"),
            QCoreApplication::translate("LauncherText", "Restore the selected backup. "
            "Remove the active installation first."),
            {
                script("uninstall.py"),
                "--game", game->text(),
                "--restore", selected
            }
        );
    }

    void saveSettings()
    {
        settings.setValue("game", game->text());
        settings.setValue("prefix", prefix->text());
        settings.sync();
    }

    bool validatePaths(bool requirePrefix)
    {
        if (
            game->text().trimmed().isEmpty()
            || !QDir(game->text()).exists()
        ) {
            QMessageBox::warning(
                this,
                QCoreApplication::translate("LauncherText", "Invalid directory"),
                QCoreApplication::translate("LauncherText", "Select a valid game directory.")
            );

            return false;
        }

        if (
            requirePrefix
            && prefix->text().trimmed().isEmpty()
        ) {
            QMessageBox::warning(
                this,
                QCoreApplication::translate("LauncherText", "Wine prefix required"),
                QCoreApplication::translate("LauncherText", "Select or enter a Wine prefix directory.")
            );

            return false;
        }

        return true;
    }

    void execute(
        const QString &program,
        const QStringList &arguments
    )
    {
        if (process.state() != QProcess::NotRunning)
            return;

        saveSettings();

        output->clear();
        controls->setEnabled(false);
        status->setText(QCoreApplication::translate("LauncherText", "Process running..."));

        auto environment = QProcessEnvironment::systemEnvironment();

        if (environment.contains("APPIMAGE")) {
            environment.remove("LD_LIBRARY_PATH");
            environment.remove("QT_PLUGIN_PATH");
            environment.remove("QT_QPA_PLATFORM_PLUGIN_PATH");
            environment.remove("QML2_IMPORT_PATH");
            environment.remove("QML_IMPORT_PATH");
            environment.remove("APPIMAGE");
            environment.remove("APPDIR");
        }

        environment.insert(
            "SACOOP_UI_LANGUAGE",
            QCoreApplication::instance()
                ->property("saGameLanguage").toString()
        );

        process.setProcessEnvironment(environment);
        process.setProgram(program);
        process.setArguments(arguments);
        process.start();
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    const QString iconPath = QDir(
        QCoreApplication::applicationDirPath()
    ).filePath(
        "../share/icons/hicolor/256x256/apps/sa-coop-launcher.png"
    );

    if (QFileInfo(iconPath).isFile())
        app.setWindowIcon(QIcon(iconPath));
    Theme::apply(app);

    QApplication::setOrganizationName("SACoopLinux");
    QApplication::setApplicationName("Launcher");

    QSettings localeSettings;
    QString locale = localeSettings.value(
        "ui/language", "system"
    ).toString();

    if (locale == "system")
        locale = QLocale::system().name();

    QTranslator qtTranslator;
    QTranslator launcherTranslator;

    if (locale == "ru" || locale.startsWith("ru_"))
        locale = "ru_RU";

    if (locale == "pt_BR" || locale == "ru_RU") {
        if (qtTranslator.load(
            locale == "ru_RU" ? "qtbase_ru" : "qtbase_pt_BR",
            QLibraryInfo::path(QLibraryInfo::TranslationsPath)
        ))
            app.installTranslator(&qtTranslator);

        if (launcherTranslator.load(QStringLiteral(":/i18n/launcher_%1.qm").arg(locale)))
            app.installTranslator(&launcherTranslator);
    }


    if (app.arguments().size() > 2) {
        QMessageBox::critical(
            nullptr,
            QCoreApplication::translate("LauncherText", "Invalid arguments"),
            QCoreApplication::translate("LauncherText", "Usage: sa-coop-launcher [tools-directory]")
        );

        return 1;
    }

    const QString tools =
        app.arguments().size() == 2
            ? app.arguments().at(1)
            : QDir(QApplication::applicationDirPath()).filePath(
                QString::fromUtf8(SA_COOP_TOOLS_RELATIVE)
            );

    for (const QString &name : {
        QString("run.sh"),
        QString("game_language.py"),
        QString("cli_i18n.py"),
        QString("doctor.py"),
        QString("verify.py"),
        QString("install.py"),
        QString("update.py"),
        QString("uninstall.py")
    }) {
        if (!QFileInfo(QDir(tools).filePath(name)).isFile()) {
            QMessageBox::critical(
                nullptr,
                QCoreApplication::translate("LauncherText", "Missing component"),
                name
            );

            return 1;
        }
    }

    app.setProperty(
        "saGameLanguage",
        QString(locale == "pt_BR" ? "pt-BR" :
                locale == "ru_RU" ? "ru" : "en")
    );

    Launcher launcher(tools);
    MenuIdentity::apply(launcher);
    launcher.show();

    return app.exec();
}
