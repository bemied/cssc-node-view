interface ImportMetaEnv {
  readonly VITE_APP_CONFIG: {
    app: {
      name: string;
      name_en: string;
      short_name: string;
      version: string;
      description: string;
    };
    frontend: {
      title_template: string;
      default_title: string;
      logo: {
        path: string;
        alt_text: string;
      };
    };
    backend: {
      description: string;
      api_title: string;
      api_description: string;
    };
    build: {
      filename_prefix: string;
      installer_name: string;
    };
  };
}
