#pragma once

#include <QApplication>
#include <QString>

namespace Theme {

inline void apply(QApplication &app)
{
    app.setStyle("Fusion");

    app.setStyleSheet(QString::fromUtf8(R"QSS(

QWidget {
    background-color: #000000;
    color: #E1E1E1;
    font-size: 14px;
}

QLabel {
    background: transparent;
}

QLabel#brandTitle {
    color: #ACCBF1;
    font-size: 44px;
    font-weight: 800;
}

QLabel#brandSubtitle {
    color: #969FA9;
    font-size: 12px;
}

QGroupBox {
    border: 1px solid #202A34;
    border-radius: 2px;
    margin-top: 16px;
    padding: 10px 12px 12px 12px;
    font-weight: 600;
    color: #ACCBF1;
}

QGroupBox::title {
    subcontrol-origin: margin;
    subcontrol-position: top left;
    padding: 2px 8px;
    left: 6px;
}

QTabWidget::pane {
    border: 1px solid #202A34;
    background: #000000;
}

QTabBar::tab {
    background: #080B0E;
    color: #8795A4;
    border: none;
    border-bottom: 3px solid transparent;
    padding: 9px 20px;
    font-weight: 700;
}

QTabBar::tab:selected {
    color: #ACCBF1;
    background: #121920;
    border-bottom-color: #ACCBF1;
}

QTabBar::tab:hover {
    color: #ACCBF1;
}

QPushButton {
    background: #0D1217;
    color: #ACCBF1;
    border: 1px solid #334353;
    border-radius: 2px;
    min-height: 22px;
    padding: 6px 14px;
    font-weight: 600;
}

QPushButton:hover {
    background: #19232D;
    border-color: #ACCBF1;
}

QPushButton:pressed {
    background: #ACCBF1;
    color: #000000;
}

QPushButton:focus {
    border-color: #ACCBF1;
}

QPushButton:disabled {
    background: #080A0C;
    color: #596571;
    border-color: #202830;
}

QPushButton#primaryAction {
    background: #ACCBF1;
    color: #101820;
    border: 1px solid #ACCBF1;
    font-size: 16px;
    font-weight: 800;
    min-height: 38px;
}

QPushButton#primaryAction:hover {
    background: #C8DEFA;
}

QPushButton#primaryAction:disabled {
    background: #25313D;
    border-color: #334353;
    color: #8997A5;
}

QLineEdit, QSpinBox, QComboBox {
    background: #090D11;
    color: #E1E1E1;
    border: 1px solid #334353;
    border-radius: 2px;
    padding: 4px 10px;
    min-height: 22px;
    selection-background-color: #ACCBF1;
    selection-color: #000000;
}

QLineEdit:focus, QSpinBox:focus, QComboBox:focus {
    border-color: #ACCBF1;
}

QPlainTextEdit {
    background: #050709;
    color: #ACCBF1;
    border: 1px solid #202A34;
    padding: 8px;
    font-family: monospace;
    font-size: 12px;
}

QScrollBar:vertical {
    background: #090D11;
    width: 12px;
    margin: 0;
}

QScrollBar::handle:vertical {
    background: #4A5A6B;
    min-height: 24px;
}

QScrollBar::handle:vertical:hover {
    background: #ACCBF1;
}

QScrollBar::add-line:vertical,
QScrollBar::sub-line:vertical {
    height: 0;
}

QToolTip {
    background: #121920;
    color: #E1E1E1;
    border: 1px solid #4A5A6B;
    padding: 6px;
}

)QSS"));
}

}
