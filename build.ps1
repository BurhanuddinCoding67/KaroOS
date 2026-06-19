# Karo OS Build Script for Windows PowerShell
# This script automates building Karo OS ISO from Windows using WSL

param(
    [string]$Target = "iso",
    [switch]$Help = $false
)

# Configuration
$ProjectName = "Karo OS"
$ProjectPath = Split-Path -Parent $MyInvocation.MyCommand.Path
$ISOOutput = Join-Path $ProjectPath "build/output/KaroOS.iso"

# Color codes
$Colors = @{
    "Success" = "Green"
    "Error"   = "Red"
    "Warning" = "Yellow"
    "Info"    = "Cyan"
}

# Helper functions
function Write-Info {
    param([string]$Message)
    Write-Host "[*] $Message" -ForegroundColor $Colors.Info
}

function Write-Success {
    param([string]$Message)
    Write-Host "[+] $Message" -ForegroundColor $Colors.Success
}

function Write-Error-Custom {
    param([string]$Message)
    Write-Host "[!] $Message" -ForegroundColor $Colors.Error
}

function Write-Warning-Custom {
    param([string]$Message)
    Write-Host "[!] $Message" -ForegroundColor $Colors.Warning
}

function Show-Help {
    Write-Host ""
    Write-Host "$ProjectName Build System (Windows PowerShell)" -ForegroundColor Cyan
    Write-Host "=============================================" -ForegroundColor Cyan
    Write-Host ""
    Write-Host "Usage: .\build.ps1 [Target]" -ForegroundColor Yellow
    Write-Host ""
    Write-Host "Available Targets:" -ForegroundColor Yellow
    Write-Host "  iso          Build complete ISO image (default)"
    Write-Host "  kernel       Build kernel only"
    Write-Host "  clean        Remove build artifacts"
    Write-Host "  distclean    Remove all build output"
    Write-Host "  rebuild      Clean and rebuild everything"
    Write-Host "  setup        Setup build environment (first time)"
    Write-Host "  shell        Open WSL terminal"
    Write-Host "  help         Show this help"
    Write-Host ""
    Write-Host "Examples:" -ForegroundColor Yellow
    Write-Host "  .\build.ps1              # Builds ISO (default)"
    Write-Host "  .\build.ps1 kernel       # Builds kernel only"
    Write-Host "  .\build.ps1 setup        # Setup environment"
    Write-Host "  .\build.ps1 -Help        # Show this help"
    Write-Host ""
}

# Main script
function Main {
    Write-Host ""
    Write-Host "================================================" -ForegroundColor Cyan
    Write-Host "$ProjectName Build System (Windows)" -ForegroundColor Cyan
    Write-Host "================================================" -ForegroundColor Cyan
    Write-Host ""

    # Check if showing help
    if ($Help) {
        Show-Help
        return
    }

    # Check if WSL is installed
    Write-Info "Checking for WSL installation..."
    $wslCheck = & { wsl --list 2>&1 }
    if ($LASTEXITCODE -ne 0) {
        Write-Error-Custom "WSL is not installed or not in PATH"
        Write-Host ""
        Write-Host "To install WSL 2, run in PowerShell as Administrator:" -ForegroundColor Yellow
        Write-Host "  wsl --install"
        Write-Host ""
        Read-Host "Press Enter to exit"
        exit 1
    }
    Write-Success "WSL found"

    # Handle special targets
    if ($Target -eq "shell") {
        Write-Info "Opening WSL terminal..."
        & wsl
        return
    }

    if ($Target -eq "setup") {
        Write-Info "Setting up build environment..."
        Write-Host "This will install required tools and may ask for password" -ForegroundColor Yellow
        Write-Host ""
        & wsl bash build/scripts/setup.sh
        Write-Host ""
        Write-Success "Setup complete! You can now build with:"
        Write-Host "  .\build.ps1 iso" -ForegroundColor Yellow
        Write-Host ""
        Read-Host "Press Enter to continue"
        return
    }

    # Check build tools
    Write-Info "Checking build tools..."
    $toolCheck = & { wsl which make 2>&1 }
    if ($LASTEXITCODE -ne 0) {
        Write-Error-Custom "Build tools not installed"
        Write-Host ""
        Write-Host "Please run setup first:" -ForegroundColor Yellow
        Write-Host "  .\build.ps1 setup" -ForegroundColor Yellow
        Write-Host ""
        Read-Host "Press Enter to exit"
        exit 1
    }
    Write-Success "Build tools found"

    # Run the build
    Write-Host ""
    Write-Info "Building $ProjectName - Target: $Target"
    Write-Host ""

    $makeCmd = "make -C $(wslpath -a '$ProjectPath') $Target"
    & wsl bash -c $makeCmd

    if ($LASTEXITCODE -ne 0) {
        Write-Host ""
        Write-Error-Custom "Build failed!"
        Write-Host ""
        Read-Host "Press Enter to exit"
        exit 1
    }

    # Success message
    Write-Host ""
    Write-Host "================================================" -ForegroundColor Green
    Write-Success "Build complete!"
    Write-Host "================================================" -ForegroundColor Green
    Write-Host ""

    # Check if ISO was created
    if (Test-Path $ISOOutput) {
        $ISOSize = (Get-Item $ISOOutput).Length / 1MB
        Write-Success "ISO file created"
        Write-Host "Location: $ISOOutput" -ForegroundColor Green
        Write-Host "Size: $([Math]::Round($ISOSize, 2)) MB" -ForegroundColor Green
        Write-Host ""
        Write-Host "To boot in VirtualBox:" -ForegroundColor Yellow
        Write-Host "  1. Create new VM"
        Write-Host "  2. Settings -> Storage -> Add ISO"
        Write-Host "  3. Select KaroOS.iso"
        Write-Host "  4. Boot VM"
    } elseif ($Target -eq "iso") {
        Write-Warning-Custom "ISO file not found after build"
    }

    Write-Host ""
    Read-Host "Press Enter to exit"
}

# Run main script
Main
