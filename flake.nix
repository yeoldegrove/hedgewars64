{
  description = "Hedgewars 64: Hedgewars fork with 64 teams, 4 hedgehogs per team and 64 team colors";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = { self, nixpkgs }:
    let
      systems = [ "x86_64-linux" "aarch64-linux" ];
      forAllSystems = f: nixpkgs.lib.genAttrs systems (system: f nixpkgs.legacyPackages.${system});

      packageFor = pkgs:
        pkgs.hedgewars.overrideAttrs (old: {
          pname = "hedgewars64";
          version = "1.0.3-64.5";
          src = ./.;
        });
    in
    {
      packages = forAllSystems (pkgs: {
        default = packageFor pkgs;
        hedgewars64 = packageFor pkgs;
      });

      apps = forAllSystems (pkgs: {
        default = {
          type = "app";
          program = "${packageFor pkgs}/bin/hedgewars";
        };
      });
    };
}
