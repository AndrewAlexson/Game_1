#ifndef RIGHT_RACQUET_H
#define RIGHT_RACQUET_H

#include <QtWidgets>

class Right_Racquet: public QObject
{
    Q_OBJECT
public:
    Right_Racquet(QPainter* in_painter,QSize in_size,QObject *parent = nullptr);
    ~Right_Racquet();
    void draw_recquet();
    void key_press_up();
    void key_release_up();
    void key_press_down();
    void key_release_down();
    void key_press_right();
    void key_release_right();
    void key_press_left();
    void key_release_left();
    void change_size(QSize in_size);
    void set_int_top(int* in_top);
    void set_game_mode(bool b);
    void set_top_ball(int* in_top);
    void speedRacquetUp();
    void speedRacquetDown();
    void setDemageLength(int inDemageLength);

private:
    QPainter* painter;
    QRect* rect;
    bool flag_key_down;
    bool flag_key_up;
    int y_top;
    bool flag_key_right;
    bool flag_key_left;
    bool flag_border_down;
    bool flag_border_up;
    int x_top;
    int d_x;
    int d_y;
    QSize* windows_size;
    QBrush* my_Brush;
    QPen* my_Pen;
    QRect* second_rect;
    int* top_racquet;
    int* top_ball;
    int counter_inertion_up;
    int counter_inertion_down;
    int counter_inertion_left;
    int counter_inertion_right;
    bool flag_mode_game;
    void manual_mode();
    void auto_mode();
    int speed_racquet;
    int demageLength;
    int demageLehgthDown;

};

#endif // RIGHT_RACQUET_H
