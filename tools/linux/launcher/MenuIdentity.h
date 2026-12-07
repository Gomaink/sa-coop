#pragma once

#include <QWidget>
#include <QFont>
#include <QPainter>
#include <QPixmap>
#include <QPolygonF>
#include <QIcon>
#include <QFontDatabase>
#include <QLabel>
#include <QPushButton>
#include <QTabBar>
#include <QCoreApplication>

namespace MenuIdentity {

inline void apply(QWidget &root)
{
    QFontDatabase::addApplicationFont(
        ":/brand/UnifrakturCook-Bold.ttf"
    );

    const auto buttons = root.findChildren<QPushButton*>();

    const QString browse = QCoreApplication::translate(
        "LauncherText", "Browse"
    );

    for (auto *button : buttons) {
        if (button->text() == browse ||
            button->text() == QStringLiteral("Browse"))
            continue;

        button->setProperty("saMenuAction", true);
        button->setText(button->text().toUpper());

        if (button->objectName() == "primaryAction")
            button->setStyleSheet(QString());
    }

    root.setStyleSheet(root.styleSheet() + QStringLiteral(R"SA(

        QLabel#brandTitle {
            font-family: "UnifrakturCook";
            font-size: 48px;
            font-weight: 700;
            color: #ACCBF1;
        }

        QLabel#brandSubtitle {
            color: #697887;
        }

        QTabWidget::pane {
            border: 1px solid #202A34;
            background: #000000;
        }

        QTabBar::tab {
            background: transparent;
            color: #718295;
            border: 1px solid transparent;
            font-size: 14px;
            font-weight: 700;
        }

        QTabBar::tab:selected {
            background: transparent;
            color: #ACCBF1;
            border-bottom: 1px solid #ACCBF1;
        }

        QTabBar::tab:hover {
            color: #ACCBF1;
        }

        QPushButton[saMenuAction="true"] {
            background: transparent;
            border: 1px solid transparent;
            color: #718295;
            font-size: 13px;
            font-weight: 700;
        }

        QPushButton[saMenuAction="true"]:hover,
        QPushButton[saMenuAction="true"]:focus {
            background: transparent;
            color: #ACCBF1;
        }

        QPushButton[saMenuAction="true"]:pressed {
            color: #FFFFFF;
        }

        QPushButton[saMenuAction="true"]:disabled {
            color: #353F4A;
            background: transparent;
        }

        QPushButton#primaryAction {
            background: transparent;
            border: 1px solid transparent;
            color: #ACCBF1;
            font-size: 24px;
            font-weight: 800;
        }

        QPushButton#primaryAction:hover {
            color: #FFFFFF;
            background: transparent;
        }

        QPushButton#primaryAction:disabled {
            color: #353F4A;
        }


        QCheckBox {
            color: #E1E1E1;
            spacing: 10px;
        }

        QCheckBox::indicator {
            width: 16px;
            height: 16px;
            border: 1px solid #718295;
            background: #0D1217;
            border-radius: 2px;
        }

        QCheckBox::indicator:unchecked:hover {
            border: 1px solid #ACCBF1;
        }

        QCheckBox::indicator:checked {
            background: #ACCBF1;
            border: 1px solid #ACCBF1;
            image: none;
        }

        QCheckBox::indicator:disabled {
            border: 1px solid #353F4A;
            background: #080B0E;
        }

    )SA"));

    root.ensurePolished();

    for (auto *button : buttons) {
        if (!button->property("saMenuAction").toBool())
            continue;

        QFont font = button->font();
        font.setStretch(120);
        font.setLetterSpacing(QFont::AbsoluteSpacing, 1.2);
        button->setFont(font);

        if (button->objectName() == "primaryAction") {
            QPixmap marker(28, 36);
            marker.fill(Qt::transparent);

            QPainter painter(&marker);
            painter.setRenderHint(QPainter::Antialiasing);
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor("#ACCBF1"));

            painter.drawPolygon(QPolygonF{
                QPointF(14, 2),
                QPointF(19, 12),
                QPointF(14, 17),
                QPointF(9, 12)
            });

            painter.drawPolygon(QPolygonF{
                QPointF(2, 14),
                QPointF(9, 10),
                QPointF(14, 17),
                QPointF(9, 21)
            });

            painter.drawPolygon(QPolygonF{
                QPointF(26, 14),
                QPointF(19, 10),
                QPointF(14, 17),
                QPointF(19, 21)
            });

            painter.drawPolygon(QPolygonF{
                QPointF(9, 21),
                QPointF(14, 34),
                QPointF(19, 21),
                QPointF(14, 17)
            });

            painter.end();

            button->setIcon(QIcon(marker));
            button->setIconSize(QSize(22, 28));
        }
    }

    for (auto *tabs : root.findChildren<QTabBar*>()) {
        QFont font = tabs->font();
        font.setStretch(120);
        font.setLetterSpacing(QFont::AbsoluteSpacing, 1.4);
        tabs->setFont(font);

        for (int i = 0; i < tabs->count(); ++i)
            tabs->setTabText(i, tabs->tabText(i).toUpper());
    }
}

}
