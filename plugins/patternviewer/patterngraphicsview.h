#include <QMouseEvent>
#include <qgraphicsview.h>

#ifndef PATTERNGRAPHICSVIEW_H
#define PATTERNGRAPHICSVIEW_H

class PatternGraphicsView : public QGraphicsView {
public:
    PatternGraphicsView();
    ~PatternGraphicsView();

    // overrides
    void setScene(QGraphicsScene *scene);
    void mouseMoveEvent(QMouseEvent *e) override;
    void mousePressEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    QGraphicsItemGroup *m_cursor;
    QGraphicsEllipseItem *m_cursorPoint;
    QGraphicsLineItem *m_cursorLine;

    bool m_cursorVisible = false;

};

#endif //
