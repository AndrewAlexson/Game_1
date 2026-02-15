#include "right_racquet.h"

Right_Racquet::Right_Racquet(QPainter *in_painter, QSize in_size, QObject *parent):
    QObject(parent),painter(in_painter)
{
    windows_size = new QSize(in_size);
    rect = new QRect(windows_size->width()-windows_size->width()/40,0,windows_size->width()/40,windows_size->height()/3);
    second_rect = new QRect(0,0,windows_size->width()/40,0);
    flag_key_down=false;
    flag_key_up=false;
    x_top=windows_size->width()-windows_size->width()/40;
    y_top=windows_size->height()/2-rect->height()/2;
    flag_key_right=false;
    flag_key_left=false;
    my_Brush=new QBrush(Qt::red, Qt::DiagCrossPattern);
    my_Pen=new QPen(Qt::blue, 3, Qt::DashLine);
    flag_border_down=false;
    flag_border_up=false;
    counter_inertion_up=0;
    counter_inertion_down=0;
    counter_inertion_left=0;
    counter_inertion_right=0;
}

Right_Racquet::~Right_Racquet()
{

}

void Right_Racquet::draw_recquet()
{
    if (flag_mode_game) manual_mode();
     else auto_mode();
}

void Right_Racquet::key_press_up()
{
    flag_key_up=true;
    counter_inertion_up = windows_size->height()/90;
    counter_inertion_down=0;
    d_y = windows_size->height()/90;
}

void Right_Racquet::key_release_up()
{
     flag_key_up=false;
}

void Right_Racquet::key_press_down()
{
    flag_key_down=true;
    counter_inertion_down = windows_size->height()/90;
    counter_inertion_up=0;
    d_y = windows_size->height()/90;
}

void Right_Racquet::key_release_down()
{
    flag_key_down=false;
}

void Right_Racquet::key_press_right()
{
     flag_key_right=true;
     d_x = windows_size->width()/160;
     counter_inertion_right = windows_size->width()/160;
     counter_inertion_left=0;
}

void Right_Racquet::key_release_right()
{
    flag_key_right=false;
}

void Right_Racquet::key_press_left()
{
    flag_key_left=true;
    d_x = windows_size->width()/160;
    counter_inertion_right=0;
    counter_inertion_left = windows_size->width()/160;
}

void Right_Racquet::key_release_left()
{
    flag_key_left=false;
}

void Right_Racquet::change_size(QSize in_size)
{
    windows_size->setWidth(in_size.width());
    windows_size->setHeight(in_size.height());
    rect->setWidth(in_size.width()/40);
    rect->setHeight(in_size.height()/3);
    second_rect->setWidth(in_size.width()/40);
    x_top=windows_size->width()-windows_size->width()/40;
    y_top=windows_size->height()/2-rect->height()/2;
    rect->moveTo(x_top,y_top);
    top_racquet[0]=x_top;
    top_racquet[1]=y_top;
    top_racquet[2]=rect->width();
    top_racquet[3]=rect->height();
    speed_racquet = windows_size->width()/150;
    d_x = windows_size->width()/150;
    d_y = windows_size->height()/80;
    demageLehgthDown = windows_size->height()*100/506;
    demageLength = demageLehgthDown;
}

void Right_Racquet::set_int_top(int *in_top)
{
    top_racquet=in_top;
    top_racquet[0]=rect->x();
    top_racquet[1]=rect->y();
    top_racquet[2]=rect->width();
    top_racquet[3]=rect->height();
}

void Right_Racquet::set_game_mode(bool b)
{
    flag_mode_game=b;
}

void Right_Racquet::set_top_ball(int *in_top)
{
    top_ball=in_top;
}

void Right_Racquet::speedRacquetUp()
{
    speed_racquet+=2;
}

void Right_Racquet::speedRacquetDown()
{
    speed_racquet-=2;
    if(speed_racquet < 1) speed_racquet = 2;
}

void Right_Racquet::setDemageLength(int inDemageLength)
{
    demageLength = inDemageLength;
}

void Right_Racquet::manual_mode()
{
    painter->setBrush(*my_Brush);
    painter->setPen(*my_Pen);
    if(counter_inertion_up) {
        y_top-=d_y;
        if (y_top<0&&!flag_border_up){
            flag_border_up=true;
        }
        if (!flag_key_up){--d_y;--counter_inertion_up;}
        if (counter_inertion_up==0)d_y = windows_size->height()/90;
    }
    else if(counter_inertion_down) {
        y_top+=d_y;
        if((y_top+rect->height())>windows_size->height()&&!flag_border_down){
            flag_border_down=true;
        }
        if (!flag_key_down){--d_y; --counter_inertion_down;}
        if (counter_inertion_down==0)d_y = windows_size->height()/90;
    }

    if(counter_inertion_left) {
        x_top-=d_x;
        if(x_top<(2*windows_size->width()/3)) x_top=2*windows_size->width()/3;
        if (!flag_key_left){--d_x;--counter_inertion_left;}
        if (counter_inertion_left==0)d_x = windows_size->width()/160;
    }
    else if(counter_inertion_right) {
        x_top+=d_x;
        if((x_top+rect->width())>windows_size->width()) x_top=windows_size->width()-rect->width();
        if (!flag_key_right){--d_x;--counter_inertion_right;}
        if (counter_inertion_right==0)d_x = windows_size->width()/160;
    }
    rect->moveTo(x_top,y_top);
    if(flag_border_down){
        second_rect->setHeight(y_top+rect->height()-windows_size->height());
        second_rect->moveTo(x_top,0);
        painter->drawRect(*second_rect);
        if(y_top<=(windows_size->height()-rect->height())){
            second_rect->setHeight(0);
            flag_border_down=false;
        }
        if(flag_border_down&&second_rect->height()>=rect->height()){
            second_rect->setHeight(0);
            y_top=0;
            rect->moveTo(x_top,y_top);
            flag_border_down=false;
        }
    }
        if(flag_border_up){
            second_rect->setHeight(-y_top);
            second_rect->moveTo(x_top,windows_size->height()-second_rect->height());
            painter->drawRect(*second_rect);
            if(y_top>=0){
                second_rect->setTop(0);
                second_rect->setHeight(0);
                flag_border_up=false;
            }
            if(flag_border_up&&second_rect->height()>=rect->height()){
                second_rect->setRect(x_top,0,rect->width(),0);
                second_rect->setTop(0);
                y_top=windows_size->height()-rect->height();
                rect->moveTo(x_top,y_top);
                flag_border_up=false;
                }
            }
    painter->drawRect(*rect);
    top_racquet[0]=rect->x();
    top_racquet[1]=rect->y();
}

void Right_Racquet::auto_mode()
{
    painter->setBrush(*my_Brush);
    painter->setPen(*my_Pen);

    //qDebug()<<"BALL: X - "<<top_ball[0]<<"; Y - "<<top_ball[1]<<"; W - "<<top_ball[2]<<"; H - "<<top_ball[3];
    if(top_ball[0]>=windows_size->width()/2)
    {
        x_top+=speed_racquet;
        if((x_top+rect->width())>windows_size->width()) x_top=windows_size->width()-rect->width();
    }
    else
    {
        x_top-=speed_racquet;
        if(x_top<(2*windows_size->width()/3)) x_top=2*windows_size->width()/3;

    }

    if(y_top>top_ball[1]-demageLength){
        y_top-=speed_racquet;
        //if (y_top<0)y_top=0;
    }
    else if(y_top<top_ball[1]-demageLehgthDown) {
        y_top+=speed_racquet;
        if((y_top+rect->height())>windows_size->height())y_top=(windows_size->height()-rect->height());
    }

    rect->moveTo(x_top,y_top);
    painter->drawRect(*rect);

    top_racquet[0]=rect->x();
    top_racquet[1]=rect->y();
}
