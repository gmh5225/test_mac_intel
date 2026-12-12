package org.neverd.compare;

import android.app.Activity;
import android.app.Instrumentation;
import android.os.Bundle;
import android.util.Base64;
import java.io.BufferedReader;
import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.nio.charset.StandardCharsets;
import java.util.concurrent.TimeUnit;

/** Runs only installed fixture executables. No intents, network or storage permissions. */
public final class Compare extends Instrumentation {
    private static final int TIMEOUT_SECONDS = 30;
    private static final int OUTPUT_CAP = 128 * 1024;

    @Override public void onCreate(Bundle args) {
        super.onCreate(args);
        start();
    }

    private void runOne(String label, String name, String argument) throws Exception {
        File lib = new File(getTargetContext().getApplicationInfo().nativeLibraryDir);
        File binary = new File(lib, "lib" + name + ".so");
        ProcessBuilder builder = new ProcessBuilder(binary.getPath());
        if (!argument.isEmpty()) builder.command().add(argument);
        builder.directory(getTargetContext().getCacheDir());
        builder.environment().put("LD_LIBRARY_PATH", lib.getPath());
        builder.redirectErrorStream(true);
        Process process = builder.start();
        ByteArrayOutputStream text = new ByteArrayOutputStream();
        try (InputStream input = process.getInputStream()) {
            long end = System.nanoTime() + TimeUnit.SECONDS.toNanos(TIMEOUT_SECONDS);
            byte[] bytes = new byte[4096];
            while (true) {
                if (System.nanoTime() > end) throw new Exception("Timed out " + name);
                if (input.available() == 0 && !process.waitFor(10, TimeUnit.MILLISECONDS)) continue;
                int n = input.read(bytes);
                if (n < 0) break;
                if (text.size() + n > OUTPUT_CAP) throw new Exception("Too much output " + name);
                text.write(bytes, 0, n);
            }
            if (!process.waitFor(TIMEOUT_SECONDS, TimeUnit.SECONDS)) throw new Exception(name);
            Bundle status = new Bundle();
            status.putString("observation", label + "," + name + "," + argument + ","
                    + process.exitValue() + "," + Base64.encodeToString(text.toByteArray(), Base64.NO_WRAP));
            sendStatus(0, status);
        } finally {
            if (process.isAlive()) process.destroyForcibly();
        }
    }

    @Override public void onStart() {
        Bundle finalState = new Bundle();
        try (BufferedReader tests = new BufferedReader(new InputStreamReader(
                getTargetContext().getAssets().open("tests.txt"), StandardCharsets.UTF_8))) {
            int pairs = 0;
            for (String line; (line = tests.readLine()) != null;) {
                String[] fields = line.split(" ");
                String id = fields[0], type = fields[1];
                String failure = type.equals("abort") || type.equals("unwind") ? "panic" : "crash";
                String[] arguments = type.equals("scalar") ? new String[]{""} : new String[]{"", failure};
                for (String argument : arguments) {
                    runOne(id, "original-" + type, argument);
                    runOne(id, id, argument);
                    pairs++;
                }
            }
            finalState.putInt("pairs", pairs);
            finish(Activity.RESULT_OK, finalState);
        } catch (Exception error) {
            finalState.putString("failure", error.toString());
            finish(Activity.RESULT_CANCELED, finalState);
        }
    }
}
