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
    void mouseReleaseEvent(QMouseEvent *e) override;
    void leaveEvent(QEvent *event) override;


private:
    void addPiece(const QPolygonF &piece);

    void extendToBounds(QLineF& line, QList<QPolygonF> &subdivisions, QList<QGraphicsPolygonItem *> &removals);

    void drawPreview(QLineF &drawnLine, QLineF &guideLine);

    void resetPreview();

    QGraphicsItemGroup *m_cursor;
    QGraphicsEllipseItem *m_previewStartPoint;
    QGraphicsEllipseItem *m_previewAnchorPoint;
    QGraphicsLineItem *m_previewLine;
    QGraphicsLineItem *m_previewGuide;
    QGraphicsEllipseItem *m_previewEndPoint;

    QGraphicsItemGroup *m_frame;
    QGraphicsLineItem *m_topVector;
    QGraphicsLineItem *m_bottomVector;
    QGraphicsLineItem *m_leftVector;
    QGraphicsLineItem *m_rightVector;

    QList<QGraphicsPolygonItem *> m_pieces;

    QPen m_linePen;
    QPen m_guidePen;
    QPen m_pointPen;
    QBrush m_pointBrush;

    QPointF m_anchorPoint;
    QPointF m_cursorPoint;

    QList<QPolygonF> m_subdivisions;
    QList<QGraphicsPolygonItem *> m_removals;

    bool m_cursorVisible = false;
    bool m_drawing = false;
    int m_cursorRadius;
};

#endif //
