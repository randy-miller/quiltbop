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
    const QPointF closestLinePoint(const QPointF& targetPoint) const;
    void addPiece(const QList<QGraphicsItem *> &piece);

    void snapToNextIntersection(QLineF& line);

    void iterateOverLines(std::function<void(QLineF)> accumulator);

    QGraphicsItemGroup *m_cursor;
    QGraphicsEllipseItem *m_cursorPoint;
    QGraphicsLineItem *m_cursorLine;
    QGraphicsLineItem *m_cursorGuide;

    QGraphicsItemGroup *m_frame;
    QGraphicsLineItem *m_topVector;
    QGraphicsLineItem *m_bottomVector;
    QGraphicsLineItem *m_leftVector;
    QGraphicsLineItem *m_rightVector;

    std::vector<QGraphicsItemGroup *> m_pieces;

    bool m_cursorVisible = false;
    bool m_drawing = false;
    int m_cursorRadius;
    QPen m_linePen;
    QPen m_guidePen;
    QPen m_pointPen;
    QBrush m_pointBrush;
    QPointF m_snapPoint;

};

#endif //
