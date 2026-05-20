#include "ball.h"

Ball::Ball(QPainter *in_painter, QSize in_size, QObject *parent):
     QObject(parent),painter(in_painter)
{
    windows_size = new QSize(in_size);
    x_top=windows_size->width()/2;
    y_top=windows_size->height()/2;
    srand(QTime::currentTime().msec());
    rect = new QRect(x_top,y_top,windows_size->width()/15,windows_size->height()/15);
    flag_new_ball=true;
    start_new_ball();
    flag_collision_racquet=true;
}

Ball::~Ball()
{

}

void Ball::draw_ball()
{
    //for git
//for git
//for git

    // check collision with left racquet
    if(x_top+d_x<=windows_size->width()/3)chek_left_collision();

    // check collision with right racquet
    if(x_top+rect->width()+d_x>=(2*windows_size->width()/3))chek_right_collision();

    // check collision with up and down border
    if((y_top+d_y)<0||(y_top+rect->height()+d_y)>windows_size->height()) d_y*=-1;

    // change flag_collision_racquet
    if(!flag_collision_racquet&&x_top>=windows_size->width()/3&&x_top<=(2*windows_size->width()/3))flag_collision_racquet=true;

    x_top+=d_x;
    y_top+=d_y;
    rect->moveTo(x_top,y_top);
    painter->drawPixmap(*rect,*pix);
    top_ball[0]=rect->x();
    top_ball[1]=rect->y();
}

void Ball::change_size(QSize in_size)
{
    windows_size->setWidth(in_size.width());
    windows_size->setHeight(in_size.height());
    x_top=windows_size->width()/2;
    y_top=windows_size->height()/2;
    rect->setWidth(in_size.width()/21);
    rect->setHeight(in_size.height()/15);
    d_l_racquet=top_racquet[3]/11;
    top_ball[0]=rect->x();
    top_ball[1]=rect->y();
    top_ball[2]=rect->width();
    top_ball[3]=rect->height();

    if(d_x>0)d_x=windows_size->width()/128;
    else d_x=-windows_size->width()/128;

    d_y = 0;
}

void Ball::set_Pixmap(QPixmap *in_pix)
{
    pix=in_pix;
}

void Ball::set_top_racquet(int *in_top_racquet)
{
    top_racquet=in_top_racquet;
    d_l_racquet=top_racquet[3]/11;
}

void Ball::set_top_right_racquet(int *in_top_right_racquet)
{
    top_right_racquet=in_top_right_racquet;
}

void Ball::set_top_ball(int *in_top)
{
    top_ball=in_top;
    top_ball[0]=rect->x();
    top_ball[1]=rect->y();
    top_ball[2]=rect->width();
    top_ball[3]=rect->height();
}

void Ball::change_point(bool b)
{
    int methodIndex = this->parent()->metaObject()->methodCount()-1;
    this->parent()->metaObject()->method(methodIndex).invoke(this->parent(),Q_ARG(bool,b));

}

void Ball::chek_left_collision()
{
    // chek collision up angle with main racquet
    if(flag_collision_racquet&&
       x_top+d_x<=(top_racquet[0]+top_racquet[2])&&
       x_top+d_x>=top_racquet[0]&&
       y_top+d_y<=(top_racquet[1]+top_racquet[3])&&
       y_top+d_y>=top_racquet[1]){
                d_x*=-1;
                flag_collision_racquet=false;
                change_angle(true);
    }
    // chek collision down angel with main racquet
    else if (flag_collision_racquet&&
             x_top+d_x<=(top_racquet[0]+top_racquet[2])&&
             x_top+d_x>=top_racquet[0]&&
             y_top+rect->height()+d_y<=(top_racquet[1]+top_racquet[3])&&
             y_top+rect->height()+d_y>=top_racquet[1]){
                    d_x*=-1;
                    flag_collision_racquet=false;
                    change_angle(false);
    }
    // chek collision down angle with second racquet
    if(flag_collision_racquet&&
       top_racquet[1]<0&&
       y_top+rect->height()+d_y>=(top_racquet[1]+windows_size->height())&&
       x_top+d_x<=(top_racquet[0]+top_racquet[2])&&
       x_top+d_x>=top_racquet[0]){
                d_x*=-1;
                flag_collision_racquet=false;
    }
    // chek collision up angle with second racquet
    else if(flag_collision_racquet&&
            top_racquet[1]>(windows_size->height()-top_racquet[3])&&
            y_top+d_y<=(top_racquet[3]-windows_size->height()+top_racquet[1])&&
            x_top+d_x<=(top_racquet[0]+top_racquet[2])&&
            x_top+d_x<=top_racquet[0]){
                    d_x*=-1;
                    flag_collision_racquet=false;
    }
    // chek collision with left border
    if((x_top+d_x)<0){d_x*=-1; change_point(true); new_ball(true); return;}
}

void Ball::chek_right_collision()
{

    // chek collision up angle with main racquet
    if(flag_collision_racquet&&
       x_top+rect->width()+d_x>=top_right_racquet[0]&&
       x_top+rect->width()+d_x<=(top_right_racquet[0]+top_right_racquet[2])&&
       y_top+d_y<=(top_right_racquet[1]+top_right_racquet[3])&&
       y_top+d_y>=top_right_racquet[1]){
            d_x*=-1;
            flag_collision_racquet=false;
            change_angle_right(true);
    }
    // chek collision down angel with main racquet
    else if (flag_collision_racquet&&
             x_top+rect->width()+d_x>=top_right_racquet[0]&&
             x_top+rect->width()+d_x<=(top_right_racquet[0]+top_right_racquet[2])&&
             y_top+rect->height()+d_y<=(top_right_racquet[1]+top_right_racquet[3])&&
             y_top+rect->height()+d_y>=top_right_racquet[1]){
                    d_x*=-1;
                    flag_collision_racquet=false;
                    change_angle_right(false);
    }
    // chek collision down angle with second racquet
    if(flag_collision_racquet&&
       top_right_racquet[1]<0&&
       y_top+rect->height()+d_y>=(top_right_racquet[1]+windows_size->height())&&
       x_top+rect->width()+d_x>=top_right_racquet[0]&&
       x_top+rect->width()+d_x<=(top_right_racquet[0]+top_right_racquet[2])){
                d_x*=-1;
                flag_collision_racquet=false;
    }
    // chek collision up angle with second racquet
    else if(flag_collision_racquet&&
            top_right_racquet[1]>(windows_size->height()-top_right_racquet[3])&&
            y_top+d_y<=(top_right_racquet[3]-windows_size->height()+top_right_racquet[1])&&
            x_top+rect->width()+d_x<=(top_right_racquet[0]+top_right_racquet[2])&&
            x_top+rect->width()+d_x>=top_right_racquet[0]){
                    d_x*=-1;
                    flag_collision_racquet=false;
    }

    // chek collision with right border
    if((x_top+rect->width()+d_x)>windows_size->width()){d_x*=-1;change_point(false);new_ball(false); return;}
}

void Ball::change_angle(bool b)
{
    int y_medium_ball=y_top+d_y+(rect->height())/2;
    int dd_y=-windows_size->height()/280;
    if(b){
        for(int i=0;i<11;++i){
            dd_y+=i;
            if(y_medium_ball>=(top_racquet[1]+d_l_racquet*i)&&
               y_medium_ball<=(top_racquet[1]+d_l_racquet*(i+1))){
                    d_y+=dd_y;
                    if(i==5){d_y=0;return;}
                    return;
            }
            if(i==10){d_y+=dd_y;return;}
        }
        d_y=d_y*windows_size->height()/1137;
    }
    else{
        for(int i=0;i<11;++i){
            dd_y+=(5*i);
            if(i==0){d_y+=dd_y;return;}
            if(y_medium_ball>=(top_racquet[1]+d_l_racquet*i)&&
               y_medium_ball<=(top_racquet[1]+d_l_racquet*(i+1))){
                    d_y+=dd_y;
                    if(i==5){d_y=0;return;}
                    return;
            }
        }
        d_y=d_y*windows_size->height()/1137;
    }
}

void Ball::change_angle_right(bool b)
{
    int y_medium_ball=y_top+d_y+(rect->height())/2;
    int dd_y=-windows_size->height()/228;
    if(b){
        for(int i=0;i<11;++i){
            dd_y+=i;
            if(y_medium_ball>=(top_right_racquet[1]+d_l_racquet*i)&&
               y_medium_ball<=(top_right_racquet[1]+d_l_racquet*(i+1))){
                    d_y+=dd_y;
                    if(i==5){d_y=0;return;}
                    d_y=d_y*windows_size->height()/1137;
                    return;
            }
            if(i==10){d_y+=dd_y;d_y=d_y*windows_size->height()/1137;return;}
        }
    }
    else{
        for(int i=0;i<11;++i){
            dd_y+=(5*i);
            if(i==0){d_y+=dd_y;d_y=d_y*windows_size->height()/1137;return;}
            if(y_medium_ball>=(top_right_racquet[1]+d_l_racquet*i)&&
               y_medium_ball<=(top_right_racquet[1]+d_l_racquet*(i+1))){
                    d_y+=dd_y;
                    if(i==5){d_y=0;return;}
                    d_y=d_y*windows_size->height()/1137;
                    return;
            }
        }

    }
}

void Ball::new_ball(bool b)
{
    if (b){
        d_x=-windows_size->width()/128;
    }
    else{
        d_x=windows_size->width()/128;
    }
    d_y=0;
    x_top=windows_size->width()/2;
    y_top=windows_size->height()/2;
}

void Ball::start_new_ball()
{
    random_int=rand()%2;
    if(random_int==0)random_int=-1;

    d_x=random_int;
    d_y=0;
    x_top=windows_size->width()/2;
    y_top=windows_size->height()/2;
}
