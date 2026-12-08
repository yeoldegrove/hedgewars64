#include <QStandardItemModel>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QColor>
#include <QMenu>
#include <QWidgetAction>
#include <QGridLayout>
#include <QPushButton>

#include "colorwidget.h"
#include "hwconsts.h"

ColorWidget::ColorWidget(QStandardItemModel *colorsModel, QWidget *parent) :
    QFrame(parent)
{
    m_colorsModel = colorsModel;

    setColor(0);
    setAutoFillBackground(true);

    connect(m_colorsModel, SIGNAL(dataChanged(QModelIndex,QModelIndex)), this, SLOT(dataChanged(QModelIndex,QModelIndex)));
}

ColorWidget::~ColorWidget()
{

}

void ColorWidget::setColor(int color)
{
    Q_ASSERT_X(color >= 0 && color < m_colorsModel->rowCount(), "ColorWidget::setColor", "Color index out of range");

    m_color = color;

    QStandardItem * item = m_colorsModel->item(m_color);

    setStyleSheet(QString("* { border: 2px solid #ffcc00; border-radius: 8px; background: %1 } :disabled { border-color: #a0a0a0; } :hover { border-color: #ffff00; }").arg(item->data().value<QColor>().name()));
    /*
    QPalette p = palette();
    p.setColor(QPalette::Window, item->data().value<QColor>());
    setPalette(p);
    */

    emit colorChanged(m_color);
}

int ColorWidget::getColor()
{
    return m_color;
}

void ColorWidget::dataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight)
{
    if(m_color >= topLeft.row() && m_color <= bottomRight.row())
        setColor(m_color);
}

void ColorWidget::mousePressEvent(QMouseEvent * event)
{
    switch(event->button())
    {
        case Qt::LeftButton:
            showColorMenu();
            break;
        case Qt::RightButton:
            previousColor();
            break;
        default:;
    }
}

void ColorWidget::showColorMenu()
{
    QMenu menu(this);
    QWidget * grid = new QWidget(&menu);
    QGridLayout * layout = new QGridLayout(grid);
    layout->setContentsMargins(4, 4, 4, 4);
    layout->setSpacing(2);

    const int columns = 8;
    const int count = m_colorsModel->rowCount();
    for (int i = 0; i < count; ++i)
    {
        QPushButton * button = new QPushButton(grid);
        button->setFixedSize(22, 22);
        button->setToolTip(tr("Color %1").arg(i));
        button->setStyleSheet(QString("background: %1; border: 1px solid #333;").arg(m_colorsModel->item(i)->data().value<QColor>().name()));
        connect(button, &QPushButton::clicked, &menu, [this, &menu, i]() {
            setColor(i);
            menu.close();
        });
        layout->addWidget(button, i / columns, i % columns);
    }

    QWidgetAction * action = new QWidgetAction(&menu);
    action->setDefaultWidget(grid);
    menu.addAction(action);
    menu.exec(mapToGlobal(QPoint(0, height())));
}

void ColorWidget::wheelEvent(QWheelEvent *event)
{
    event->accept();
    if(event->delta() > 0)
        previousColor();
    else
        nextColor();
}

void ColorWidget::nextColor()
{
    setColor((m_color + 1) % m_colorsModel->rowCount());
}

void ColorWidget::previousColor()
{
    setColor((m_color + m_colorsModel->rowCount() - 1) % m_colorsModel->rowCount());
}
