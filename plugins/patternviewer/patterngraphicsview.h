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

    void clearHighlight();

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

    bool mergePiecesAroundLine(QLineF line, QList<QGraphicsPolygonItem *> borderPieces, QGraphicsPolygonItem *mergedPiece);

    bool highlightLineUnderCursor();

    QGraphicsItemGroup *m_cursor;
    QGraphicsEllipseItem *m_previewStartPoint;
    QGraphicsEllipseItem *m_previewAnchorPoint;
    QGraphicsLineItem *m_previewLine;
    QGraphicsLineItem *m_previewGuide;
    QGraphicsEllipseItem *m_previewEndPoint;

    QGraphicsLineItem *m_highlightedLine;
    QGraphicsPolygonItem *m_highlightedLineParent;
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
            subdivisionPolys.clear();
            removalPolys.clear();
        }
    };

    DrawingAction m_currentAction;
    QList<DrawingAction> m_actions;

    // merge two polygons at the point where they meet along a line
    //
    void mergePolys(QPolygonF leftPoly, // the polygon to merge into
                    QPolygonF rightPoly, // the polygon to be merged
                    bool linewise, // do the left polygon's points meet the line's points in order, or opposite order
                    int leftP1, // index of the point matching the line's p1 in the left polygon
                    int leftP2, // index of the point matching the line's p2 in the left polygon
                    int rightP1, // index of the point matching the line's p1 in the right polygon
                    int rightP2, // index of the point matching the line's p2 in the left polygon
                    QPolygonF &newPoly // the merged polygon
        );

    template<typename T>
    void iterateOverPoly(QPolygonF &poly, std::function<void(QLineF, int, T&)> fun, T &acc);
};

#endif //
