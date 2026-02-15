#ifndef BALL_H
#define BALL_H
#include <QtWidgets>

class Ball: public QObject
{
    Q_OBJECT
public:
     Ball(QPainter* in_painter,QSize in_size,QObject *parent = nullptr);
    ~Ball();
     void draw_ball();
     void change_size(QSize in_size);
     void set_Pixmap(QPixmap* in_pix);
     void set_top_racquet(int* in_top_racquet);
     void set_top_right_racquet(int* in_top_right_racquet);
     void set_top_ball(int* in_top);
 private:
     QPainter* painter;
     int y_top;
     int x_top;
     int d_x;
     int d_y;
     int random_int;
     QSize* windows_size;
     QPixmap* pix;
     QRect* rect;
     int* top_racquet;
     int* top_right_racquet;
     int* top_ball;
     bool flag_collision_racquet;
     void change_point(bool b);
     void chek_left_collision();
     void chek_right_collision();
     int d_l_racquet;
     void change_angle(bool b);
     void change_angle_right(bool b);
     void new_ball(bool b);
     void start_new_ball();
     bool flag_new_ball;


};

#endif // BALL_H
