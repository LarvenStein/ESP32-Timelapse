function timelapseApp() {
  return {
    captures: [],
    showPopover: false,
    isProcessing: false,
    progress: 0,
    progressText: "",
    config: {
      fps: 15,
      quality: "medium",
      resolution: "original",
      batchSize: 10,
    },

    async init() {
      try {
        const response = await fetch("/captures.json");
        if (!response.ok) {
          alert(
            `Something went wrong: ${response.status} - ${response.statusText}`
          );
          return;
        }
        this.captures = await response.json();
      } catch (error) {
        console.error("Error fetching captures:", error);
        alert("Failed to load captures");
      }
    },

    generateFFmpegCommand() {
      const crf = this.getQualityCRF();
      const preset = this.getPresetName();
      const scaleFilter = this.getScaleFilter();

      let cmd = `ffmpeg -framerate ${this.config.fps} -pattern_type glob -i "*.jpg"`;

      if (scaleFilter) {
        cmd += ` -vf "${scaleFilter}"`;
      }

      cmd += ` -c:v mpeg4 -crf ${crf} -preset ${preset} -pix_fmt yuv420p timelapse.mp4`;

      return cmd;
    },

    getQualityCRF() {
      const crfMap = {
        high: 18,
        medium: 23,
        low: 28,
      };
      return crfMap[this.config.quality] || 23;
    },

    getPresetName() {
      const presetMap = {
        high: "slow",
        medium: "medium",
        low: "fast",
      };
      return presetMap[this.config.quality] || "medium";
    },

    getScaleFilter() {
      const scaleMap = {
        original: null,
        "1080p":
          "scale=1920:1080:force_original_aspect_ratio=decrease,pad=1920:1080:(ow-iw)/2:(oh-ih)/2",
        "720p":
          "scale=1280:720:force_original_aspect_ratio=decrease,pad=1280:720:(ow-iw)/2:(oh-ih)/2",
        "480p":
          "scale=854:480:force_original_aspect_ratio=decrease,pad=854:480:(ow-iw)/2:(oh-ih)/2",
      };
      return scaleMap[this.config.resolution];
    },

    getResolutionDimensions() {
      const dimMap = {
        original: null,
        "1080p": { width: 1920, height: 1080 },
        "720p": { width: 1280, height: 720 },
        "480p": { width: 854, height: 480 },
      };
      return dimMap[this.config.resolution];
    },

    getQualityBitrate() {
      const bitrateMap = {
        high: 8000000, // 8 Mbps
        medium: 4000000, // 4 Mbps
        low: 2000000, // 2 Mbps
      };
      return bitrateMap[this.config.quality] || 4000000;
    },

    async loadImage(url) {
      return new Promise((resolve, reject) => {
        const img = new Image();
        img.crossOrigin = "anonymous";
        img.onload = () => resolve(img);
        img.onerror = reject;
        img.src = `/captures/${url}`;
      });
    },

    async compileTimelapse() {
      if (this.captures.length === 0) {
        alert("No captures available to compile");
        return;
      }

      // Check browser support
      if (!window.MediaRecorder) {
        alert(
          "Your browser does not support video recording. Please use the local FFmpeg method shown below."
        );
        return;
      }

      this.isProcessing = true;
      this.progress = 0;

      try {
        this.progressText = "Preparing canvas...";

        // Load first image to get dimensions
        const firstImg = await this.loadImage(this.captures[0]);
        const targetDim = this.getResolutionDimensions();

        let canvasWidth, canvasHeight;
        if (targetDim) {
          canvasWidth = targetDim.width;
          canvasHeight = targetDim.height;
        } else {
          canvasWidth = firstImg.width;
          canvasHeight = firstImg.height;
        }

        // Create canvas
        const canvas = document.createElement("canvas");
        canvas.width = canvasWidth;
        canvas.height = canvasHeight;
        const ctx = canvas.getContext("2d");

        // Setup MediaRecorder
        const stream = canvas.captureStream(this.config.fps);
        const bitrate = this.getQualityBitrate();

        const mediaRecorder = new MediaRecorder(stream, {
          mimeType: "video/webm;codecs=vp9",
          videoBitsPerSecond: bitrate,
        });

        const chunks = [];
        mediaRecorder.ondataavailable = (e) => {
          if (e.data.size > 0) {
            chunks.push(e.data);
          }
        };

        // Start recording
        mediaRecorder.start();

        // Calculate frame duration
        const frameDuration = 1000 / this.config.fps;

        // Process images
        const totalImages = this.captures.length;

        for (let i = 0; i < totalImages; i++) {
          this.progressText = `Processing image ${i + 1}/${totalImages}...`;
          this.progress = (i / totalImages) * 90;

          const img = await this.loadImage(this.captures[i]);

          // Clear canvas
          ctx.fillStyle = "#000";
          ctx.fillRect(0, 0, canvasWidth, canvasHeight);

          // Calculate scaling to fit image while maintaining aspect ratio
          const scale = Math.min(
            canvasWidth / img.width,
            canvasHeight / img.height
          );

          const scaledWidth = img.width * scale;
          const scaledHeight = img.height * scale;
          const x = (canvasWidth - scaledWidth) / 2;
          const y = (canvasHeight - scaledHeight) / 2;

          // Draw image
          ctx.drawImage(img, x, y, scaledWidth, scaledHeight);

          // Wait for frame duration
          await new Promise((resolve) => setTimeout(resolve, frameDuration));
        }

        this.progressText = "Finalizing video...";
        this.progress = 95;

        // Stop recording and wait for final data
        await new Promise((resolve) => {
          mediaRecorder.onstop = resolve;
          mediaRecorder.stop();
        });

        // Create video blob
        const blob = new Blob(chunks, { type: "video/webm" });

        // Download
        const url = URL.createObjectURL(blob);
        const a = document.createElement("a");
        a.href = url;
        a.download = `timelapse_${new Date().getTime()}.webm`;
        a.click();
        URL.revokeObjectURL(url);

        this.progress = 100;
        this.progressText = "Complete!";

        setTimeout(() => {
          this.showPopover = false;
          this.isProcessing = false;
          this.progress = 0;
          this.progressText = "";
        }, 1500);
      } catch (error) {
        console.error("Error compiling timelapse:", error);
        alert(
          `Failed to compile timelapse: ${error.message}\n\nFor better compatibility, please use the local FFmpeg method shown below.`
        );
        this.isProcessing = false;
        this.progress = 0;
        this.progressText = "";
      }
    },
  };
}
