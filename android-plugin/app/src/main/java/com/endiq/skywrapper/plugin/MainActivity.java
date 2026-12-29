package com.endiq.skywrapper.plugin;

import android.app.Activity;
import android.content.ClipData;
import android.content.ClipboardManager;
import android.content.Context;
import android.content.pm.PackageInfo;
import android.content.pm.PackageManager;
import android.os.Build;
import android.os.Bundle;
import android.view.View;
import android.widget.TextView;
import android.widget.Toast;

import java.io.File;

/**
 * Sky Wrapper renderer plugin info screen.
 * Purely informational: version, packaged architectures, device status and
 * how to enable the renderer in a launcher. No settings, no customization.
 */
public class MainActivity extends Activity {

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        String version = "?";
        try {
            PackageInfo pi = getPackageManager().getPackageInfo(getPackageName(), 0);
            version = pi.versionName;
        } catch (PackageManager.NameNotFoundException ignored) {
        }
        TextView chip = (TextView) findViewById(R.id.version_chip);
        chip.setText("v" + version);

        String abi = Build.SUPPORTED_ABIS.length > 0 ? Build.SUPPORTED_ABIS[0] : "unknown";
        String libPath = getApplicationInfo().nativeLibraryDir;
        final boolean present = new File(libPath, "libsw.so").exists();

        TextView status = (TextView) findViewById(R.id.status_line);
        if (present) {
            status.setText("Ready — this device will load the " + abi + " build of libsw.so");
        } else {
            status.setText("libsw.so not found in " + libPath);
            findViewById(R.id.status_dot).setBackgroundResource(R.drawable.dot_off);
        }

        TextView path = (TextView) findViewById(R.id.lib_path);
        path.setText(libPath);
        path.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                copyLibraryPath();
            }
        });
    }

    private void copyLibraryPath() {
        ClipboardManager cm =
                (ClipboardManager) getSystemService(Context.CLIPBOARD_SERVICE);
        if (cm != null) {
            cm.setPrimaryClip(ClipData.newPlainText(
                    "Sky Wrapper library path",
                    getApplicationInfo().nativeLibraryDir));
            Toast.makeText(this, "Library path copied", Toast.LENGTH_SHORT).show();
        }
    }
}
