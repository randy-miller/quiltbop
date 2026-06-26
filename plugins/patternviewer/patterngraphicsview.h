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

protected:
    void mouseMoveEvent(QMouseEvent *e) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *e) override;
    void leaveEvent(QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override {
        if (event->key() == Qt::Key_BracketLeft) {
            undo();
        }
        // Always call base class implementation
        QGraphicsView::keyPressEvent(event);
    }

    void undo();


private:
    void addPiece(const QPolygonF &piece);

    void extendToBounds(QLineF& line, QList<QPolygonF> &subdivisions, QList<QGraphicsPolygonItem *> &removals);

    void drawPreview(QLineF &drawnLine, QLineF &guideLine);

    void resetPreview();

    void deleteHighlightedLine();

    bool highlightLineUnderCursor();

    QGraphicsItemGroup *m_cursor;
    QGraphicsEllipseItem *m_previewStartPoint;
    QGraphicsEllipseItem *m_previewAnchorPoint;
    QGraphicsLineItem *m_previewLine;
    QGraphicsLineItem *m_previewGuide;
    QGraphicsEllipseItem *m_previewEndPoint;

    QGraphicsLineItem *m_highlightedLine;
    QList<QGraphicsPolygonItem *> m_borderPieces;

    QGraphicsItemGroup *m_frame;
    QGraphicsLineItem *m_topVector;
    QGraphicsLineItem *m_bottomVector;
    QGraphicsLineItem *m_leftVector;
    QGraphicsLineItem *m_rightVector;

    QList<QGraphicsPolygonItem *> m_pieces;
    QList<QGraphicsPolygonItem *> m_session;

    QPen m_linePen;
    QPen m_guidePen;
    QPen m_pointPen;
    QPen m_highlightPen;
    QBrush m_pointBrush;

    QPointF m_anchorPoint;
    QPointF m_cursorPoint;
    QLineF m_borderLine;


    bool m_cursorVisible = false;
    bool m_drawing = false;
    bool m_clearing = false;
    int m_cursorRadius;

    struct DrawingAction {
        QList<QPolygonF> subdivisionPolys;
        QList<QGraphicsPolygonItem *> subdivisions;
        QList<QGraphicsPolygonItem *> removals;
        QList<QPolygonF> removalPolys;

        void clear() {
            subdivisions.clear();
            removals.clear();
        }
    };

    DrawingAction m_currentAction;
    QList<DrawingAction> m_actions;


};

#endif //
