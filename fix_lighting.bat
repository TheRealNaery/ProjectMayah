@echo off
echo Applying lighting fixes to Unreal Engine project...
echo.
echo Please run these commands in the Unreal Engine console:
echo.
echo r.DefaultFeature.AutoExposure 0
echo r.Exposure.Bias 5.0
echo r.EyeAdaptation.MinBrightness 0.1  
echo r.EyeAdaptation.MaxBrightness 10.0
echo r.Lumen.GlobalIllumination.SkyLightLeaking 1
echo r.SkyLight.RealTimeReflectionCapture 1
echo.
echo To open console: Press ` (backtick) or ~ (tilde) in the editor
echo.
pause