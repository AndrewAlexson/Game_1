#ifndef RACQUET_H
#define RACQUET_H
#include <QtWidgets>

class Racquet: public QObject
{
    Q_OBJECT
public:
    Racquet(QPainter* in_painter,QSize in_size,QObject *parent = nullptr);
    ~Racquet();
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
    void setDemageLength(int inDemageLehgth);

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
    int counter_inertion_up;
    int counter_inertion_down;
    int counter_inertion_left;
    int counter_inertion_right;
    int* top_ball;
    bool flag_mode_game;
    void manual_mode();
    void auto_mode();
    int speed_racquet;
    int demageLehgth;
    int demageLehgthDown;

};

#endif // RACQUET_H
