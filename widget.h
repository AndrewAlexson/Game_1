#ifndef WIDGET_H
#define WIDGET_H

#include <QtWidgets>
#include <QTimer>
#include "Racquet.h"
#include "ball.h"
#include "right_racquet.h"
#include <QDateTime>

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
private slots:
    void slot_timer_frame();
    void slot_change_point(bool b);
private:
    QPainter* painter;
    QPainter* draw_painter;
    QPixmap* pix;
    QPixmap* pix_fon;
    QPixmap* pix_ball;
    QTimer* timer_frame;
    Racquet* left_racquet;
    Right_Racquet* right_racquet;
    Ball* ball;
    int* top_left_racquet;
    int* top_right_racquet;
    int* top_ball;
    QLCDNumber* LCD;
    int left_point;
    int right_point;
    QString* s_LCD;
    bool flag_mode_game;
    QMessageBox* box_choice_mode;
    int pointFactor;
    int boxChoiceResult;
    int frameCounter;
    const int maxFrameCount = 60;
    int racquetDemageLength;
    int maxDemageLength;
    int minDemageLength;

protected:
    virtual void paintEvent(QPaintEvent *event);
    virtual void keyPressEvent(QKeyEvent *event);
    virtual void keyReleaseEvent(QKeyEvent *event); 
    virtual void resizeEvent(QResizeEvent *event);
};
#endif // WIDGET_H
