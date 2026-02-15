#include "widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    pix_fon=new QPixmap(":/Fon_kosmos.png");
    pix_ball=new QPixmap(":/NLO_2.png");
    pix=new QPixmap(this->size());
    painter=new QPainter(pix);
    painter->setRenderHint(QPainter::Antialiasing,true);
    qDebug()<<"START Pix size - "<<pix->width()<<"  "<<pix->height();
    painter->drawPixmap(0,0,*pix_fon);

    draw_painter=new QPainter;

    top_left_racquet=new int[4];
    top_right_racquet=new int[4];
    top_ball=new int[4];

    left_racquet=new Racquet(painter,this->size(),this);
    left_racquet->set_int_top(top_left_racquet);
    left_racquet->set_top_ball(top_ball);
    left_racquet->set_game_mode(true);
    right_racquet=new Right_Racquet(painter,this->size(),this);
    right_racquet->set_int_top(top_right_racquet);
    right_racquet->set_top_ball(top_ball);
    right_racquet->set_game_mode(true);

    ball=new Ball(painter,this->size(),this);
    ball->set_Pixmap(pix_ball);
    ball->set_top_racquet(top_left_racquet);
    ball->set_top_right_racquet(top_right_racquet);
    ball->set_top_ball(top_ball);

    LCD=new QLCDNumber(this);
    LCD->setFrameStyle(QFrame::NoFrame);
    LCD->setGeometry(this->width()/2-this->width()/20,0,this->width()/10,this->height()/14);
    LCD->setAutoFillBackground(true);
    s_LCD=new QString;
    left_point=0;
    right_point=0;
    *s_LCD=QString::number(left_point)+" : "+QString::number(right_point);
    LCD->display(*s_LCD);

    box_choice_mode=new QMessageBox(QMessageBox::Question,tr("Выбор режима игры"),
                                    tr("Выберите количество игроков?"),
                                    QMessageBox::NoButton ,this);
    QFont font_dialog=box_choice_mode->font();
    font_dialog.setPointSize(22);
    box_choice_mode->setFont(font_dialog);
    box_choice_mode->setWindowFlags(Qt::Window|Qt::CustomizeWindowHint|Qt::WindowTitleHint);
    box_choice_mode->addButton(tr("Один игрок"),QMessageBox::AcceptRole);
    box_choice_mode->addButton(tr("Два игрока"),QMessageBox::DestructiveRole);
    box_choice_mode->addButton(tr("Два ИИ"),QMessageBox::RejectRole);
    box_choice_mode->setGeometry(this->width()/3,this->height()/3,this->width()/3,this->height()/3);

    frameCounter = 0;

    showMaximized();
    //showFullScreen();
    repaint();

    boxChoiceResult=box_choice_mode->exec();
    switch (boxChoiceResult) {
    case 0:
        right_racquet->set_game_mode(false);
        left_racquet->set_game_mode(true);
        break;
    case 1:
        right_racquet->set_game_mode(true);
        left_racquet->set_game_mode(true);
        break;
    case 2:
        right_racquet->set_game_mode(false);
        left_racquet->set_game_mode(false);
        break;
    default:
        break;
    }
    pointFactor = 1;

    timer_frame=new QTimer(this);
    connect(timer_frame, SIGNAL(timeout()), this, SLOT(slot_timer_frame()));
    timer_frame->start(15);
}

Widget::~Widget()
{

}


void Widget::slot_timer_frame()
{
    frameCounter++;
    if(frameCounter == maxFrameCount){
        frameCounter = 0;
        qsrand(QDateTime::currentMSecsSinceEpoch());
        racquetDemageLength = qrand() % ((maxDemageLength + 1) - minDemageLength) + minDemageLength;
        left_racquet->setDemageLength(racquetDemageLength);
        qsrand(QDateTime::currentMSecsSinceEpoch());
        racquetDemageLength = qrand() % ((maxDemageLength + 1) - minDemageLength) + minDemageLength;
        right_racquet->setDemageLength(racquetDemageLength);
    }
    repaint();
}

void Widget::slot_change_point(bool b)
{
    if(b){
       right_point++;
        *s_LCD=QString::number(left_point)+" : "+QString::number(right_point);
        if(s_LCD->size()>LCD->digitCount()){
            LCD->setDigitCount(s_LCD->size());
            if (LCD->digitCount()==6)
            LCD->setGeometry(this->width()/2-this->width()/16,0,this->width()/8,this->height()/14);
            if (LCD->digitCount()==7)
            LCD->setGeometry(this->width()/2-this->width()/14,0,this->width()/7,this->height()/14);
        }

        LCD->display(*s_LCD);
        if (left_point == right_point) pointFactor = 1;
        else if((right_point - left_point) == pointFactor){
                left_racquet->speedRacquetUp();
                right_racquet->speedRacquetDown();
                pointFactor++;
        }
    }
    else{
        left_point++;
        *s_LCD=QString::number(left_point)+" : "+QString::number(right_point);
        if(s_LCD->size()>LCD->digitCount()){
            LCD->setDigitCount(s_LCD->size());
            if (LCD->digitCount()==6)
            LCD->setGeometry(this->width()/2-this->width()/16,0,this->width()/8,this->height()/14);
            if (LCD->digitCount()==7)
            LCD->setGeometry(this->width()/2-this->width()/14,0,this->width()/7,this->height()/14);
        }
        LCD->display(*s_LCD);
        if (left_point == right_point) pointFactor = 1;
        else if((left_point - right_point) == pointFactor){
            right_racquet->speedRacquetUp();
            left_racquet->speedRacquetDown();
            pointFactor++;
        }
    }
}


void Widget::paintEvent(QPaintEvent *event)
{

    painter->drawPixmap(this->rect(),*pix_fon);
    left_racquet->draw_recquet();
    right_racquet->draw_recquet();
    ball->draw_ball();

    draw_painter->begin(this);
    draw_painter->drawPixmap(0,0,*pix);
    draw_painter->end();
}

void Widget::keyPressEvent(QKeyEvent *event)
{
    switch(event->key())
      {
       case Qt::Key_W:
            left_racquet->key_press_up();
            break;
       case Qt::Key_S:
            left_racquet->key_press_down();
            break;
       case Qt::Key_D:
            left_racquet->key_press_right();
         break;
       case Qt::Key_A:
             left_racquet->key_press_left();
             break;
       case Qt::Key_Up:
             right_racquet->key_press_up();
             break;
       case Qt::Key_Down:
             right_racquet->key_press_down();
             break;
       case Qt::Key_Right:
             right_racquet->key_press_right();
             break;
       case Qt::Key_Left:
             right_racquet->key_press_left();
             break;
      }
}

void Widget::keyReleaseEvent(QKeyEvent *event)
{
    switch(event->key())
      {
       case Qt::Key_W:
            left_racquet->key_release_up();
            break;
       case Qt::Key_S:
            left_racquet->key_release_down();
            break;
       case Qt::Key_D:
            left_racquet->key_release_right();
            break;
       case Qt::Key_A:
            left_racquet->key_release_left();
            break;
       case Qt::Key_Up:
            right_racquet->key_release_up();
            break;
       case Qt::Key_Down:
            right_racquet->key_release_down();
            break;
       case Qt::Key_Right:
            right_racquet->key_release_right();
            break;
       case Qt::Key_Left:
            right_racquet->key_release_left();
    }
}

void Widget::resizeEvent(QResizeEvent *event)
{
        //qDebug()<<"ResizeEvent!!!";
        box_choice_mode->setGeometry(this->width()/3,this->height()/3,this->width()/3,this->height()/3);
        left_racquet->change_size(this->size());
        right_racquet->change_size(this->size());
        ball->change_size(this->size());
        maxDemageLength = this->height()*100/548;
        minDemageLength = this->height()*100/705;
        LCD->setGeometry(this->width()/2-this->width()/20,0,this->width()/10,this->height()/14);
        if (LCD->digitCount()==6)
        LCD->setGeometry(this->width()/2-this->width()/16,0,this->width()/8,this->height()/14);
        if (LCD->digitCount()==7)
        LCD->setGeometry(this->width()/2-this->width()/14,0,this->width()/7,this->height()/14);
        painter->end();
        delete pix;
        pix=new QPixmap(this->size());
        painter->begin(pix);
        painter->drawPixmap(this->rect(),*pix_fon);
        LCD->show();
        //qDebug()<<"NEW Pix size - "<<pix->width()<<"  "<<pix->height();

}

