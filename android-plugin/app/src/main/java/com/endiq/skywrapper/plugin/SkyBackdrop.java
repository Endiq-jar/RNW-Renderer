package com.endiq.skywrapper.plugin;

import android.animation.ValueAnimator;
import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.LinearGradient;
import android.graphics.Matrix;
import android.graphics.Paint;
import android.graphics.Shader;
import android.util.AttributeSet;
import android.view.View;
import android.view.animation.LinearInterpolator;

/**
 * Full-screen animated night-sky gradient backdrop.
 * Purely decorative; no settings, no interaction.
 */
public class SkyBackdrop extends View {

    private static final int[] SKY_COLORS = {
            Color.parseColor("#070C16"),
            Color.parseColor("#0E1B30"),
            Color.parseColor("#16345C"),
            Color.parseColor("#0E1B30"),
            Color.parseColor("#070C16")
    };

    private final Paint paint = new Paint();
    private final Matrix matrix = new Matrix();
    private LinearGradient shader;
    private ValueAnimator animator;

    public SkyBackdrop(Context context) {
        super(context);
    }

    public SkyBackdrop(Context context, AttributeSet attrs) {
        super(context, attrs);
    }

    public SkyBackdrop(Context context, AttributeSet attrs, int defStyleAttr) {
        super(context, attrs, defStyleAttr);
    }

    @Override
    protected void onSizeChanged(int w, int h, int oldw, int oldh) {
        float diag = (float) Math.hypot(w, h);
        shader = new LinearGradient(
                0, 0, diag, 0,
                SKY_COLORS,
                new float[] { 0f, 0.30f, 0.50f, 0.70f, 1f },
                Shader.TileMode.CLAMP);
    }

    @Override
    protected void onDraw(Canvas canvas) {
        if (shader == null) {
            return;
        }
        paint.setShader(shader);
        canvas.drawRect(0, 0, getWidth(), getHeight(), paint);
    }

    @Override
    protected void onAttachedToWindow() {
        super.onAttachedToWindow();
        animator = ValueAnimator.ofFloat(0f, 360f);
        animator.setDuration(24000);
        animator.setRepeatCount(ValueAnimator.INFINITE);
        animator.setInterpolator(new LinearInterpolator());
        animator.addUpdateListener(new ValueAnimator.AnimatorUpdateListener() {
            @Override
            public void onAnimationUpdate(ValueAnimator animation) {
                if (shader == null) {
                    return;
                }
                matrix.reset();
                matrix.postRotate(
                        (Float) animation.getAnimatedValue(),
                        getWidth() / 2f,
                        getHeight() / 2f);
                shader.setLocalMatrix(matrix);
                invalidate();
            }
        });
        animator.start();
    }

    @Override
    protected void onDetachedFromWindow() {
        super.onDetachedFromWindow();
        if (animator != null) {
            animator.cancel();
            animator = null;
        }
    }
}
