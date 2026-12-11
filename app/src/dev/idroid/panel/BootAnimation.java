// SPDX-License-Identifier: GPL-3.0-or-later

package local.runnerlab.panel;

import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;

final class BootAnimation {
    static final float INTRO = 0.6f;
    static final float WIDTH = 100, TOP = -30, BOTTOM = 30;
    private final Paint fill = new Paint(Paint.ANTI_ALIAS_FLAG);

    void draw(Canvas canvas, float cx, float cy, float unit, float time) {
        canvas.save();
        canvas.translate(cx, cy);
        canvas.scale(unit, unit);
        fill.setColor(Color.WHITE);
        fill.setAlpha((int)(255 * Math.min(1f, Math.max(0f, time / INTRO))));
        for (int left : new int[] {-38, 2}) {
            canvas.drawRect(left, TOP, left + 12, BOTTOM, fill);
            canvas.drawRect(left, BOTTOM - 12, left + 32, BOTTOM, fill);
        }
        canvas.restore();
    }
}
